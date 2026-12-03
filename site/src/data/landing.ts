// ─────────────────────────────────────────────
// Orbiscreen - Landing page content (EN / AR)
// https://github.com/shadow-x78/orbiscreen
// ─────────────────────────────────────────────

import type { Lang } from '../lib/site';
import { RUST_VERSION, VERSION_TAG } from '../lib/version';

export type IconKey = 'screens' | 'display' | 'chip' | 'pen' | 'usb' | 'lock';

export interface Tile {
  icon: IconKey;
  title: string;
  body: string;
}

export interface Step {
  num: string;
  title: string;
  body: string;
  mono: string;
}

export interface Landing {
  hero: {
    title: string;
    sub: string;
    primary: string;
    secondary: string;
    trust: string;
  };
  capabilities: {
    title: string;
    tiles: Tile[];
  };
  howItWorks: {
    title: string;
    steps: Step[];
    footnote: string;
  };
  platform: {
    title: string;
    sub: string;
    doctorLabel: string;
    doctorCmd: string;
    doctorOut: string;
    rows: { name: string; status: string }[];
  };
  performance: {
    title: string;
    stats: { value: string; label: string }[];
  };
  install: {
    title: string;
    hostLabel: string;
    clientsLabel: string;
  };
  oss: {
    title: string;
    body: string;
    primary: string;
    secondary: string;
    stats: { key: string; value: string }[];
  };
}

const en: Landing = {
  hero: {
    title: 'Use your tablet as a second screen.',
    sub: `Works with any Android device. Connect over your network or a USB cable. No extra setup, no special permissions.`,
    primary: 'Get Orbiscreen',
    secondary: 'View on GitHub',
    trust: 'Works on Linux with KDE, GNOME, Sway, and more',
  },
  capabilities: {
    title: "What it does.",
    tiles: [
      {
        icon: 'screens',
        title: 'Extends your desktop',
        body: 'A real second monitor your system sees and manages like any other screen. Move windows freely.',
      },
      {
        icon: 'pen',
        title: 'Touch and stylus work',
        body: "Touch, pen, and keyboard input work in your desktop apps.",
      },
      {
        icon: 'usb',
        title: 'Network or USB',
        body: 'Connect wirelessly over your local network, or plug in a USB cable for a wired connection.',
      },
      {
        icon: 'display',
        title: 'Stays responsive',
        body: "Video stays smooth so the screen feels responsive.",
      },
    ],
  },
  howItWorks: {
    title: 'Set up in three steps.',
    steps: [
      {
        num: '01',
        title: 'Install on your computer',
        body: 'Download and install Orbiscreen on your Linux desktop.',
        mono: '',
      },
      {
        num: '02',
        title: 'Install on your tablet',
        body: 'Get the Android app from F-Droid or install it directly.',
        mono: '',
      },
      {
        num: '03',
        title: 'Connect and go',
        body: 'Open both apps, connect, and your tablet becomes a second screen.',
        mono: '',
      },
    ],
    footnote: '',
  },
  platform: {
    title: 'Works on Linux.',
    sub: 'Supports KDE, GNOME, COSMIC, Sway, Hyprland, and X11 desktops.',
    doctorLabel: '# check setup',
    doctorCmd: '$ orbiscreen doctor',
    doctorOut: '✓ ready',
    rows: [
      { name: 'KDE Plasma · Wayland', status: '✓ ready' },
      { name: 'GNOME · COSMIC · Sway', status: '✓ ready' },
      { name: 'Hyprland · wlroots', status: '✓ ready' },
      { name: 'X11 (any desktop)', status: '✓ ready' },
    ],
  },
  performance: {
    title: 'Fast enough to draw.',
    stats: [
      { value: '< 40 ms', label: 'end-to-end delay' },
      { value: 'USB', label: 'wired mode' },
      { value: 'Wi-Fi', label: 'wireless mode' },
      { value: '8K', label: 'max resolution' },
    ],
  },
  install: {
    title: 'Install in minutes.',
    hostLabel: 'Desktop app',
    clientsLabel: 'Tablet / phone app',
  },
  oss: {
    title: 'Open source.',
    body: 'GPL-3.0. Written in Rust. Linux and Android releases are signed.',
    primary: 'Star on GitHub',
    secondary: 'Contributing guide',
    stats: [
      { key: 'License', value: 'GPL-3.0' },
      { key: 'Language', value: `Rust ${RUST_VERSION}+` },
      { key: 'Release', value: VERSION_TAG },
    ],
  },
};

const ar: Landing = {
  hero: {
    title: 'حوّل تابلتك إلى شاشة ثانية.',
    sub: 'يعمل مع أي جهاز Android. اتصل عبر الشبكة أو كابل USB. بلا إعدادات معقدة أو صلاحيات خاصة.',
    primary: 'تثبيت Orbiscreen',
    secondary: 'شاهد على GitHub',
    trust: 'يعمل على Linux مع KDE وGNOME وSway وغيرها',
  },
  capabilities: {
    title: 'ما يفعله.',
    tiles: [
      {
        icon: 'screens',
        title: 'يمد سطح المكتب',
        body: 'شاشة ثانية حقيقية يراها النظام ويديرها كأي شاشة أخرى. انقل النوافذ بحرية.',
      },
      {
        icon: 'pen',
        title: 'اللمس والقلم يعملان',
        body: 'اللمس والقلم ولوحة المفاتيح في التابلت تعمل طبيعيًا داخل تطبيقات سطح المكتب.',
      },
      {
        icon: 'usb',
        title: 'شبكة أو USB',
        body: 'اتصال لاسلكي عبر الشبكة المحلية، أو كابل USB للاتصال السلكي.',
      },
      {
        icon: 'display',
        title: 'يبقى متجاوبًا',
        body: 'الفيديو يبقى سلسًا فتبدو الشاشة متجاوبة.',
      },
    ],
  },
  howItWorks: {
    title: 'الإعداد في ثلاث خطوات.',
    steps: [
      {
        num: '01',
        title: 'ثبّت على الكمبيوتر',
        body: 'نزّل وثبّت Orbiscreen على سطح مكتب Linux.',
        mono: '',
      },
      {
        num: '02',
        title: 'ثبّت على التابلت',
        body: 'احصل على تطبيق Android من F-Droid أو ثبّته مباشرة.',
        mono: '',
      },
      {
        num: '03',
        title: 'اتصل وابدأ',
        body: 'افتح التطبيقين، اتصل، ويصبح تابلتك شاشة ثانية.',
        mono: '',
      },
    ],
    footnote: '',
  },
  platform: {
    title: 'يعمل على Linux.',
    sub: 'KDE وGNOME وCOSMIC وSway وHyprland وبيئات X11 الكلاسيكية كلها مدعومة.',
    doctorLabel: '# افحص إعدادك',
    doctorCmd: '$ orbiscreen doctor',
    doctorOut: '✓ كل شيء يبدو جيدًا — جاهز للبث',
    rows: [
      { name: 'KDE Plasma · Wayland', status: '✓ جاهز' },
      { name: 'GNOME · COSMIC · Sway', status: '✓ جاهز' },
      { name: 'Hyprland · wlroots', status: '✓ جاهز' },
      { name: 'X11 (أي بيئة)', status: '✓ جاهز' },
    ],
  },
  performance: {
    title: 'تفاعلي لدرجة الرسم عليه.',
    stats: [
      { value: '< 40 ms', label: 'تأخير شامل' },
      { value: 'USB', label: 'وضع سلكي' },
      { value: 'Wi-Fi', label: 'وضع لاسلكي' },
      { value: '8K', label: 'أقصى دقة' },
    ],
  },
  install: {
    title: 'جاهز خلال دقائق.',
    hostLabel: 'تطبيق سطح المكتب',
    clientsLabel: 'تطبيق التابلت / الهاتف',
  },
  oss: {
    title: 'مفتوح المصدر.',
    body: 'برخصة GPL-3.0 ومكتوب بـ Rust. إصدارات Linux وAndroid موقعة.',
    primary: 'أضف نجمة على GitHub',
    secondary: 'دليل المساهمة',
    stats: [
      { key: 'الرخصة', value: 'GPL-3.0' },
      { key: 'اللغة', value: `Rust ${RUST_VERSION}+` },
      { key: 'الإصدار', value: VERSION_TAG },
    ],
  },
};

export const landing: Record<Lang, Landing> = { en, ar };
