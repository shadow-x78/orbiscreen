// ─────────────────────────────────────────────
// Orbiscreen - site worker
// https://github.com/shadow-x78/orbiscreen
// ─────────────────────────────────────────────


const CANONICAL_HOST = 'orbiscreen.com';
const CANONICAL_HOSTS = new Set([CANONICAL_HOST, `www.${CANONICAL_HOST}`]);
const REDIRECT_HOSTS = new Set([`www.${CANONICAL_HOST}`]);

function nonce() {
  const bytes = new Uint8Array(16);
  crypto.getRandomValues(bytes);
  let binary = '';
  for (const byte of bytes) binary += String.fromCharCode(byte);
  return btoa(binary);
}

function mirrorPath(pathname) {
  if (pathname === '/' || pathname === '') return '/index.md';
  if (pathname === '/ar' || pathname === '/ar/') return '/ar/index.md';
  return `${pathname.replace(/\/$/, '')}.md`;
}

function isDocumentPath(pathname) {
  if (pathname.endsWith('.md')) return false;
  const last = pathname.split('/').pop() ?? '';
  return last === '' || !last.includes('.');
}

let cspCache = { value: '', at: 0 };
let cspPromise;

function cspFor(env, url) {
  const now = Date.now();
  if (cspCache.value && now - cspCache.at < 5 * 60_000) {
    return Promise.resolve(cspCache.value);
  }
  if (!cspPromise) {
    const cspUrl = new URL('/_csp.txt', url);
    cspPromise = env.ASSETS.fetch(new Request(cspUrl.toString(), { method: 'GET' }))
      .then((response) => (response.ok ? response.text() : ''))
      .then((value) => {
        if (value) cspCache = { value, at: Date.now() };
        return value;
      })
      .catch(() => '')
      .finally(() => {
        cspPromise = null;
      });
  }
  return cspPromise;
}

function withMarkdownHeaders(response, mirrorUrl, status, body) {
  const headers = new Headers(response.headers);
  headers.set('content-type', 'text/markdown; charset=utf-8');
  headers.set('vary', 'accept');
  headers.set('content-location', mirrorUrl.pathname);
  headers.set('x-markdown', '1');
  return new Response(body, { status, headers });
}

export default {
  async fetch(request, env) {
    const url = new URL(request.url);

    const headerHost = request.headers.get('host');
    const hostname = (headerHost ? headerHost.split(':')[0] : url.hostname).toLowerCase();

    if (REDIRECT_HOSTS.has(hostname)) {
      url.protocol = 'https:';
      url.hostname = CANONICAL_HOST;
      url.port = '';
      return new Response(null, {
        status: 301,
        headers: {
          location: url.toString(),
          'cache-control': 'public, max-age=3600',
        },
      });
    }

    const wantsMarkdown = /\btext\/markdown\b/i.test(request.headers.get('accept') || '');
    if (wantsMarkdown && isDocumentPath(url.pathname)) {
      const mirrorUrl = new URL(request.url);
      mirrorUrl.pathname = mirrorPath(url.pathname);
      mirrorUrl.search = '';
      const mirror = await env.ASSETS.fetch(
        new Request(mirrorUrl.toString(), { method: 'GET', headers: request.headers }),
      );
      if (mirror.ok) {
        const body = request.method === 'HEAD' ? null : mirror.body;
        return withMarkdownHeaders(mirror, mirrorUrl, mirror.status, body);
      }
    }

    const response = await env.ASSETS.fetch(request);

    if (!CANONICAL_HOSTS.has(hostname)) {
      const headers = new Headers(response.headers);
      headers.set('x-robots-tag', 'noindex, nofollow');
      return new Response(response.body, { status: response.status, headers });
    }

    const contentType = response.headers.get('content-type') || '';
    if (!contentType.includes('text/html') || !isDocumentPath(url.pathname)) {
      return response;
    }

    const mirrorUrl = new URL(request.url);
    mirrorUrl.pathname = mirrorPath(url.pathname);
    mirrorUrl.search = '';
    const headers = new Headers(response.headers);
    headers.set('vary', 'accept');
    headers.append('link', `<${mirrorUrl.toString()}>; rel="alternate"; type="text/markdown"`);

    const csp = await cspFor(env, url);
    if (!csp) return new Response(response.body, { status: response.status, headers });

    if (request.method !== 'GET') {
      headers.set('content-security-policy', csp);
      return new Response(response.body, { status: response.status, headers });
    }

    const value = nonce();
    const policy = csp.replace(/(script-src\b[^;]*)/i, `$1 'nonce-${value}'`);
    headers.set('content-security-policy', policy);

    const transformed = new HTMLRewriter()
      .on('script', {
        element(element) {
          if (!element.getAttribute('src') && !element.getAttribute('nonce')) {
            element.setAttribute('nonce', value);
          }
        },
      })
      .transform(response);

    const finalHeaders = new Headers(transformed.headers);
    finalHeaders.set('vary', 'accept');
    finalHeaders.append('link', `<${mirrorUrl.toString()}>; rel="alternate"; type="text/markdown"`);
    finalHeaders.set('content-security-policy', policy);

    return new Response(transformed.body, { status: transformed.status, headers: finalHeaders });
  },
};
