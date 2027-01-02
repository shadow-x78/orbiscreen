<div align="center">

<a href="https://github.com/shadow-x78/orbiscreen">
  <img src="https://raw.githubusercontent.com/shadow-x78/orbiscreen/main/assets/logo/orbiscreen-banner-ar.png" alt="شعار Orbiscreen" width="100%" />
</a>

# Orbiscreen

شاشة ثانية لنظام Linux باستخدام جهاز Android لوحي أو هاتف.

[![الإصدار](https://img.shields.io/badge/version-0.54.1-2563eb?style=for-the-badge&logo=semver)](CHANGELOG.md)
[![الرخصة](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=for-the-badge&logo=gnu)](LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=for-the-badge&logo=rust)
![المنصة](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=for-the-badge&logo=linux)

</div>

<a href="README.md">🇬🇧 English</a> · <a href="README_AR.md">🇸🇦 العربية</a>

**الموقع:** [orbiscreen.com](https://orbiscreen.com) · **التوثيق:** [orbiscreen.com/docs](https://orbiscreen.com/docs)

## نظرة عامة

يحوّل Orbiscreen جهاز Android لوحياً أو هاتفاً إلى شاشة ثانية لسطح مكتب Linux. ينشئ المضيف شاشة افتراضية عبر EVDI أو كمخرج أصيل لمدير النوافذ في KDE Plasma وwlroots، ثم يرمّز العرض بصيغة H.264 ويبثه إلى Android أو المتصفح. تُرسَل اللمس والفأرة ولوحة المفاتيح وإدخال القلم الحساس للضغط إلى المضيف.

[فيديو تجريبي](https://github.com/user-attachments/assets/673ec492-3b99-4508-b444-5d3599153e31)

يمكن ضبط الشاشة الافتراضية بدقة تصل إلى 7680x4320 (8K). على شبكة Wi-Fi مضبوطة مع ترميز عتادي، يتراوح زمن الاستجابة المعتاد من الشاشة إلى الشاشة بين 25 و40 ms.

## المزايا

<div dir="rtl" align="right">

- إنشاء شاشة افتراضية عبر XDG Desktop Portal في GNOME 46+ وKDE Plasma 6+، وعبر IPC لمدير النوافذ في wlroots، وعبر EVDI في X11 وCOSMIC
- ترميز H.264 عبر NVENC أو VA-API أو x264، مع ضبط GOP ومعدل البت للبث المحلي
- نقل البث عبر UDP Annex-B مع تصحيح Reed-Solomon، وWebTransport، وUSB AOA، وHTTP MPEG-TS كخيار احتياطي
- تطبيق Android بواجهة Material 3 بسمتي فاتحة وداكنة، وعميل ويب عبر WebTransport وWebCodecs
- إدخال القلم بحساسية ضغط تصل إلى 4095 مستوى، مع الميلان والتحليق، عبر جهاز لوح رقمي في <code dir="ltr">uinput</code>
- وضع لوحة اللمس مع النقر المزدوج والسحب، مقيّد بحدود الشاشة الافتراضية
- اكتشاف المضيف عبر mDNS، أو الإدخال اليدوي، أو فحص اختياري للشبكة الفرعية
- خدمة D-Bus وواجهة أوامر ووحدة systemd للمستخدم
- تحكم بالمضيف: القفل والتعتيم وإلغاء التعتيم وCtrl+Alt+Del، مع حزم Linux وAndroid موقعة

</div>

## دعم بيئات سطح المكتب

<div dir="rtl" align="right">

| البيئة | الشاشة الثانية الافتراضية | الالتقاط | الإدخال |
| :--- | :---: | :---: | :---: |
| KDE Plasma (Wayland) | ✅ أصيل عبر Portal أو zkde-screencast، بلا root | ✅ PipeWire | ✅ portal RemoteDesktop وuinput |
| COSMIC (Wayland) | ⚠️ عبر EVDI ‏(<code dir="ltr">doctor --fix</code>) | ✅ Portal ScreenCast (PipeWire) | ✅ uinput وRemoteDesktop |
| Sway / Hyprland / wlroots | ✅ مخرج headless عبر IPC، بلا root | ✅ wlr-screencopy | ✅ virtual-pointer وvirtual-keyboard |
| GNOME (Wayland) | ✅ Portal Virtual ‏(GNOME 46+) أو EVDI | ✅ Portal ScreenCast (PipeWire) | ✅ portal RemoteDesktop محفوظ |
| XFCE / MATE / LXQt / Cinnamon (X11) | ✅ عبر EVDI | ✅ عكس الجذر بـXShm | ✅ XTEST وuinput |
| غيرها | ✅ عبر EVDI | أفضل متوفر | أفضل متوفر |

</div>

يطبع <code dir="ltr">orbiscreen doctor</code> مدير النوافذ المكتشف وخطة الالتقاط والاعتماديات الناقصة. ويثبّت <code dir="ltr">orbiscreen doctor --fix</code> وحدة نواة EVDI على التوزيعات المكتشفة. التفاصيل في [دعم بيئات سطح المكتب](docs/DE_SUPPORT_AR.md).

## التثبيت

**أوبونتو وPop!_OS ولينكس مينت (PPA):**

<div dir="ltr" align="left">

```bash
sudo add-apt-repository ppa:shadow-x78/ppa -y
sudo apt update && sudo apt install orbiscreen -y
```

</div>

**فيدورا (COPR):**

<div dir="ltr" align="left">

```bash
sudo dnf copr enable shadow-x78/orbiscreen -y
sudo dnf install orbiscreen -y
```

</div>

**آرش لينكس ومانجارو (PKGBUILD):**

<div dir="ltr" align="left">

```bash
git clone https://github.com/shadow-x78/orbiscreen.git
cd orbiscreen
makepkg -si
```

</div>

**AppImage:** نزّل <code dir="ltr">orbiscreen-x86_64.AppImage</code> من [صفحة الإصدارات](https://github.com/shadow-x78/orbiscreen/releases) وشغّله.

**Flatpak:** نزّل <code dir="ltr">orbiscreen-x86_64.flatpak</code> من [صفحة الإصدارات](https://github.com/shadow-x78/orbiscreen/releases) وثبّته عبر <code dir="ltr">flatpak install --user orbiscreen-x86_64.flatpak</code>.

**من المصدر:**

<div dir="ltr" align="left">

```bash
git clone https://github.com/shadow-x78/orbiscreen.git ~/Orbiscreen
cd ~/Orbiscreen && ./scripts/install.sh
```

</div>

**Android:** ثبّت <code dir="ltr">orbiscreen-android-release.apk</code> من [صفحة الإصدارات](https://github.com/shadow-x78/orbiscreen/releases). هذا هو الإصدار المباشر الموصى به مع تحديثات داخل التطبيق؛ وF-Droid لا يزال قيد المراجعة. تستخدم نسخة GitHub ونسخة F-Droid توقيعين مختلفين، لذا لا يمكن تثبيت إحداهما فوق الأخرى. يتطلب الانتقال بينهما إزالة التطبيق القديم أولاً، مع فقدان بيانات التطبيق المحلية.

## الاستخدام

شغّل الخدمة في المقدمة، أو فعّل وحدة systemd للمستخدم:

<div dir="ltr" align="left">

```bash
orbiscreen start
systemctl --user enable --now orbiscreen
```

</div>

الأوامر:

<div dir="ltr" align="left">

```bash
orbiscreen start                              # تشغيل مع اكتشاف البيئة تلقائياً
orbiscreen start --width 1920 --height 1080 --fps 60
orbiscreen display set 1920x1080@60            # تثبيت دقة العرض
orbiscreen doctor                             # التشخيص
orbiscreen doctor --fix                       # تثبيت الاعتماديات الناقصة
orbiscreen pair list                          # مراجعة طلبات اقتران الأجهزة
orbiscreen pair approve                       # قبول أحدث طلب اقتران
orbiscreen profile list                       # عرض ملفات تعريف العرض المحفوظة
orbiscreen stop                               # إيقاف الخدمة الجارية
orbiscreen update                             # التحقق من توفر إصدار أحدث
```

</div>

شغّل <code dir="ltr">orbiscreen version</code> أو <code dir="ltr">orbiscreen update</code> لمعرفة ما إذا توفر إصدار أحدث. عيّن <code dir="ltr">ORBISCREEN_NO_UPDATE_CHECK=1</code> لتعطيل الفحص في البيئات دون اتصال أو المحدودة.

يُختار المرمِّز من ملف الإعدادات لا من سطر الأوامر:

<div dir="ltr" align="left">

```toml
[encode]
preferred_encoder = "auto"   # auto أو nvenc أو vaapi أو x264
```

</div>

افتح تطبيق Android واختر المضيف المكتشف، ثم أدخل توكن الجلسة (يصل عبر mDNS أو يُقرأ بأمر <code dir="ltr">orbiscreen doctor</code>).

### ملفات تعريف العرض

على KDE Plasma Wayland، يحفظ Orbiscreen ملفات تعريف لكل جهاز تتضمن وضع الالتقاط (<code dir="ltr">extended</code> أو <code dir="ltr">mirror</code>) والدقة ومعدل التحديث والتكبير والدوران وموضع الشاشة الافتراضية نسبة إلى شاشة مرجعية. تحفظ الملفات بصمة الجهاز وتخطيط شاشات المضيف، لذا يُطبَّق الملف المطابق تلقائياً عند إعادة اتصال الجهاز. يمكن إدارتها من واجهة المضيف (العرض ← ملفات تعريف العرض) أو الطرفية أو إعدادات تطبيق Android والويب.

تستخدم ملفات تعريف المرآة نسخ مخرجات KWin (<code dir="ltr">kscreen-doctor output.&lt;virtual&gt;.mirror.&lt;source&gt;</code>) وتتطلب KDE Plasma 6.7 أو أحدث. لا تدعمها بقية البيئات وتعيد <code dir="ltr">profiles_unsupported</code>. تُخزَّن الملفات في <code dir="ltr">~/.config/orbiscreen/profiles.toml</code>، ويمكن حذفها أو إعادة تسميتها عبر <code dir="ltr">orbiscreen profile delete</code> و<code dir="ltr">orbiscreen profile rename</code>.

<div dir="ltr" align="left">

```bash
orbiscreen profile save Portable --no-auto
orbiscreen profile mirror Drawing --source eDP-1
orbiscreen profile list
orbiscreen profile apply Portable
```

</div>

### خيارات نافذة سطح المكتب

تستخدم واجهة المضيف إطار Orbiscreen المخصص الدائري افتراضياً. عند اكتشاف مدير نوافذ مبلط أو سكربت تبلط في KDE مثل Krohnkite أو Polonium أو Sway أو Hyprland أو Niri، تنتقل تلقائياً إلى إطار سطح المكتب الأصلي. افتح قائمة **المزيد** (<code dir="ltr">...</code>) ثم **النافذة** لتغيير ذلك يدوياً:

- **استخدام إطار النظام**: يحذف الشريط المخصص وظل الإطار والهوامش الدائرية ويستخدم تزيين سطح المكتب الأصلي. يُفعَّل تلقائياً في بيئات التبليط لتلتصق النوافذ بلا فراغات.

يبقي الشريط المخصص أزرار النافذة على اليمين في اللغات من اليسار إلى اليمين، ويعكسها إلى اليسار في اللغات من اليمين إلى اليسار مثل العربية. يُحفظ خيار الإطار في <code dir="ltr">~/.config/orbiscreen/gui.json</code> ويُطبَّق فوراً دون إعادة تشغيل الواجهة. ويتبع الشريط والقائمة لغة الواجهة.

### إطفاء شاشة Android عند نوم المضيف

عند قفل جلسة المضيف أو خمولها أو تعليقها (يُكتشف ذلك عبر logind وواجهة ScreenSaver في freedesktop)، يمكن لأجهزة Android المتصلة تعتيم شاشتها: يعرض التطبيق غطاءً أسود، ويضبط سطوع النافذة على 0، ويمنع اللمس والقلم مع استمرار البث وبقاء السطح (Surface) نشطاً. عند عودة المضيف إلى النشاط يُزال الغطاء ويُستعاد السطوع ويعود البث فوراً، مع إعادة الاتصال إذا كان المضيف قد عُلّق. يمكن تفعيل الخيار من إعدادات تطبيق Android ← جلسة العرض ← **إطفاء الشاشة عند نوم المضيف** (مفعّل افتراضياً).

لا يسمح Android لتطبيق عادي بإطفاء لوحة الشاشة عتادياً دون قفل الجهاز، لذا يُستخدم غطاء أسود وسطوع 0. تبدو الشاشة مطفأة على ألواح AMOLED، بينما تبقى الإضاءة الخلفية على LCD بأدنى سطوع. تعرض نقطة النهاية <code dir="ltr">/api/host-state</code> حالة المضيف للعملاء المصرح لهم؛ ويعيد المضيف القديم 404 فيتعامل التطبيق معه كمضيف نشط.

## التوثيق

<div dir="rtl" align="right">

توجد هذه الأدلة أيضاً على [orbiscreen.com/docs](https://orbiscreen.com/docs) مع البحث وتبديل اللغة ونسخ Markdown لكل صفحة. للإبلاغ عن مشكلة أو طرح سؤال، افتح [GitHub Issue](https://github.com/shadow-x78/orbiscreen/issues).

| الوثيقة | الوصف |
| :--- | :--- |
| [DE_SUPPORT_AR.md](docs/DE_SUPPORT_AR.md) | دعم بيئات سطح المكتب وخطط الالتقاط |
| [TROUBLESHOOTING_AR.md](docs/TROUBLESHOOTING_AR.md) | استكشاف الأخطاء الشائعة وإصلاحها |

</div>

### اصطلاحات الكوميت والإصدار

<div dir="rtl" align="right">

يبدأ عنوان كل كوميت بـ <code dir="ltr">orbiscreen | </code>:

- تغيير عادي: <code dir="ltr">orbiscreen | &lt;type&gt;: &lt;summary&gt;</code>
- كوميت الإصدار: <code dir="ltr">orbiscreen | vX.Y.Z | &lt;type&gt;: &lt;summary&gt;</code> (أضف <code dir="ltr">(#issue)</code> عند وجوده)

الأنواع المسموحة: <code dir="ltr">feat</code> و<code dir="ltr">fix</code> و<code dir="ltr">chore</code> و<code dir="ltr">docs</code> و<code dir="ltr">build</code> و<code dir="ltr">refactor</code> و<code dir="ltr">test</code>. فعّل خطاف Git المحلي مرة واحدة لكل نسخة عبر <code dir="ltr">git config core.hooksPath .githooks</code>، وتتحقق CI من القاعدة نفسها للكوميتات الجديدة.

كل إصدار كوميت واحد على <code dir="ltr">main</code> يتضمن رفع الإصدار والسجل و<code dir="ltr">metainfo</code> وبصمات التحقق وتحديث Flatpak المعتمد على الوسم. لا تدفع كوميت بيانات وصفية إضافياً بعد كوميت الإصدار: مانيفست Flatpak داخل المستودع يتبع وسم الإصدار، ويُضاف hash مصدر Nix فقط في نسخة تقديم Nixpkgs الخارجية.

</div>

## الرخصة

مرخّص تحت [رخصة GPL-3.0](LICENSE).

---

<div align="center">

بُني بواسطة <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[سجل التغييرات](CHANGELOG.md) ·
[الأمان](SECURITY.md)

<sub>&copy; 2026 Orbiscreen</sub>

</div>
