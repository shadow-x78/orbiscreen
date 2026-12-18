// ─────────────────────────────────────────────
// Orbiscreen - Markdown mirror path rules
// https://github.com/shadow-x78/orbiscreen
// ─────────────────────────────────────────────

export function mirrorPath(pathname) {
  if (pathname === '/' || pathname === '') return '/index.md';
  if (pathname === '/ar' || pathname === '/ar/') return '/ar/index.md';
  return `${pathname.replace(/\/$/, '')}.md`;
}

export function isDocumentPath(pathname) {
  if (pathname.endsWith('.md')) return false;
  const last = pathname.split('/').pop() ?? '';
  return last === '' || !last.includes('.');
}

export function urlForHtmlPath(relativeHtmlPath) {
  let path = relativeHtmlPath.replace(/\.html$/, '');
  if (path === 'index') return '/';
  if (path === 'ar/index') return '/ar';
  if (path.endsWith('/index')) path = path.slice(0, -'/index'.length);
  return `/${path}`;
}

export function canonicalForMarkdownPath(relativeMdPath, siteUrl) {
  const withoutExt = relativeMdPath.replace(/\.md$/, '');
  if (withoutExt === 'index') return `${siteUrl}/`;
  if (withoutExt === 'ar/index') return `${siteUrl}/ar`;
  return `${siteUrl}/${withoutExt}`;
}
