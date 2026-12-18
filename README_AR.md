<div align="center">

<a href="https://github.com/shadow-x78/orbiscreen">
  <img src="https://raw.githubusercontent.com/shadow-x78/orbiscreen/main/assets/logo/orbiscreen-banner-ar.png" alt="شعار Orbiscreen" width="100%" />
</a>

# Orbiscreen

شاشة ثانية لنظام Linux باستخدام جهاز لوحي أو هاتف Android.

[![الإصدار](https://img.shields.io/badge/version-0.53.5-2563eb?style=for-the-badge&logo=semver)](CHANGELOG.md)
[![الرخصة](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=for-the-badge&logo=gnu)](LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=for-the-badge&logo=rust)
![المنصة](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=for-the-badge&logo=linux)

</div>

---

## اللغة

<a href="README.md">🇬🇧 English</a> · <a href="README_AR.md">🇸🇦 العربية</a>

**الموقع:** [orbiscreen.com](https://orbiscreen.com) · **التوثيق:** [orbiscreen.com/docs](https://orbiscreen.com/docs)

---

## فهرس المحتويات

- [نظرة عامة](#نظرة-عامة)
- [المقارنة](#المقارنة)
- [حالات الاستخدام](#حالات-الاستخدام)
- [المزايا](#المزايا)
- [دعم بيئات سطح المكتب](#دعم-بيئات-سطح-المكتب)
- [التثبيت](#التثبيت)
- [الاستخدام](#الاستخدام)
- [الأسئلة الشائعة](#الأسئلة-الشائعة)
- [التوثيق](#التوثيق)
- [الرخصة](#الرخصة)

---

<a id="overview"></a>
## نظرة عامة

يحوّل Orbiscreen جهازا لوحيا أو هاتفا من Android إلى شاشة عرض ثانية لسطح مكتب Linux. ينشئ المضيف شاشة افتراضية إما كشاشة على مستوى النواة عبر مشغّل <code dir="ltr">evdi</code> (في COSMIC وGNOME وX11)، أو كمخرج أصيل لمدير النوافذ على KDE Plasma وبيئات wlroots، بدون صلاحيات root وبدون نوافذ مشاركة. تُرمَّز الشاشة بصيغة H.264 وتُبث إلى تطبيق Android أو إلى المتصفح، مع تحكم عكسي باللمس المتعدد والفأرة ولوحة المفاتيح وقلم بحساسية ضغط.

https://github.com/user-attachments/assets/673ec492-3b99-4508-b444-5d3599153e31

<a id="comparison"></a>
## المقارنة

<div dir="rtl" align="right">

| الإمكانية | Spacedesk | Deskreen | Weylus | Sidecar | **Orbiscreen** |
| :--- | :---: | :---: | :---: | :---: | :---: |
| مضيف Linux | ❌ ويندوز فقط | ✅ عبر المتصفح | ✅ عبر المتصفح | ❌ ماك فقط | ✅ |
| Wayland وX11 | ❌ | ⚠️ وصلة وهمية | ⚠️ تكرار فقط | ❌ | ✅ أصيل |
| شاشة ممتدة | ✅ ويندوز فقط | ❌ وصلة HDMI وهمية | ❌ تكرار فقط | ✅ أبل فقط | ✅ شاشة افتراضية |
| تطبيق أندرويد أصلي | ✅ | ❌ متصفح | ❌ متصفح | ❌ آيباد فقط | ✅ Compose |
| ترميز عتادي | ✅ | ❌ | ⚠️ | ✅ | ✅ NVENC وVA-API |
| زمن الاستجابة المقاس | ‏~50-80 ms | ‏~150-300 ms | ‏~80-120 ms | ‏~30 ms | ‏~25-40 ms |
| ضغط القلم وميلهانه | ❌ | ❌ | ⚠️ قلم فقط | ✅ | ✅ ‏4095 مستوى |
| لمس وفأرة عكسيان | ✅ | ❌ | ⚠️ قلم فقط | ✅ | ✅ متعدد اللمس |
| بلا root على KDE وwlroots | غير متاح | ✅ | ❌ | غير متاح | ✅ |
| مفتوح المصدر | ❌ | ✅ ‏GPL-3.0 | ✅ ‏AGPL-3.0 | ❌ | ✅ ‏GPL-3.0 |

</div>

<a id="use-cases"></a>
## حالات الاستخدام

<ul dir="rtl" style="padding-right:1.2em">
<li>شاشة ثانية لجهازك اللوحي (Samsung Galaxy Tab، Xiaomi Pad، Lenovo Tab) دون شراء شاشة محمولة.</li>
<li>لوح رسم رقمي بحساسية ضغط وميلان في Krita وGIMP وBlender وInkscape.</li>
<li>شاشة رأسية للقراءة والبرمجة، تتبدل تلقائيا ً مع تدوير الجهاز.</li>
<li>تشغيل سلكي: ينقل Android Open Accessory البث على كابل USB دون واي فاي ودون <code dir="ltr">adb reverse</code>.</li>
</ul>

<a id="features"></a>
## المزايا

<ul dir="rtl">
<li>إنشاء الشاشة الافتراضية عبر XDG Desktop Portal على GNOME 46+ وKDE Plasma 6+، وعبر IPC لمدير النوافذ في بيئات wlroots، وعبر EVDI على X11 وCOSMIC.</li>
<li>دعم القلم: 4095 مستوى ضغط، وزوايا ميلان، وتتبع التحليق في الهواء، تظهر كجهاز لوح رقمي في نواة Linux عبر <code dir="ltr">uinput</code>.</li>
<li>وضع لوحة اللمس مع إيماءة النقر المزدوج والسحب، مع تقييد المؤشر داخل حدود الشاشة الافتراضية.</li>
<li>ترميز منخفض الكمون: H.264 عبر NVENC أو VA-API أو x264، مع ضبط GOP والتحكم بالمعدل للشبكات المحلية.</li>
<li>مسارات نقل متعددة: UDP Annex-B مع تصحيح Reed-Solomon، وWebTransport للمتصفحات، وUSB AOA على قنوات Bulk، وHTTP MPEG-TS للتراجع.</li>
<li>اكتشاف المضيف عبر mDNS، أو بالإدخال اليدوي، أو بماسح اختياري للشبكة الفرعية.</li>
<li>عميل ويب يعمل في متصفحات Chromium دون تثبيت، عبر WebTransport وWebCodecs.</li>
<li>تطبيق Android بواجهة Material 3 مع سمتي فاتحة وداكنة.</li>
<li>تحكم بالمضيف عبر واجهة موثقة: قفل الشاشة، والتعتيم، وإلغاء التعتيم، وCtrl+Alt+Del.</li>
<li>خدمة D-Bus وواجهة أوامر (<code dir="ltr">orbiscreen start</code> و<code dir="ltr">stop</code> و<code dir="ltr">doctor</code>) مع وحدة systemd للمستخدم.</li>
<li>توقيع تشفيري لحزم Linux وAndroid الصادرة.</li>
</ul>

<a id="desktop-support"></a>
## دعم بيئات سطح المكتب

<div dir="rtl" align="right">

| البيئة | شاشة ثانية افتراضية | الالتقاط | الإدخال |
| :--- | :---: | :---: | :---: |
| KDE Plasma (Wayland) | ✅ أصيل عبر Portal أو zkde-screencast، بلا root | ✅ PipeWire | ✅ portal RemoteDesktop وuinput |
| COSMIC (Wayland) | ⚠️ عبر EVDI ‏(doctor --fix) | ✅ Portal ScreenCast (PipeWire) | ✅ uinput وRemoteDesktop |
| Sway / Hyprland / wlroots | ✅ مخرج headless عبر IPC، بلا root | ✅ wlr-screencopy | ✅ virtual-pointer وvirtual-keyboard |
| GNOME (Wayland) | ✅ Portal Virtual ‏(GNOME 46+) أو EVDI | ✅ Portal ScreenCast (PipeWire) | ✅ portal RemoteDesktop محفوظ |
| XFCE / MATE / LXQt / Cinnamon (X11) | ✅ عبر EVDI | ✅ عكس الجذر بـXShm | ✅ XTEST وuinput |
| غيرها | ✅ عبر EVDI | أفضل متوفر | أفضل متوفر |

</div>

يطبع <code dir="ltr">orbiscreen doctor</code> مدير النوافذ المكتشف وخطة الالتقاط وما ينقص النظام؛ ويثبّت <code dir="ltr">orbiscreen doctor --fix</code> وحدة نواة EVDI على التوزيعات المكتشفة. التفاصيل في [دعم بيئات سطح المكتب](docs/DE_SUPPORT_AR.md).

<a id="installation"></a>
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

**Android:** ثبّت <code dir="ltr">orbiscreen-android-release.apk</code> من [صفحة الإصدارات](https://github.com/shadow-x78/orbiscreen/releases). هذا هو البناء المباشر الموصى به مع تحديثات داخل التطبيق؛ وF-Droid لا يزال قيد المراجعة. إذا كنت قد ثبّت نسخة F-Droid سابقا، فثبّت APK من GitHub فوقها: لا حاجة إلى إزالة التطبيق وتبقى بياناتك محفوظة.

**حزم أخرى:** ملفات Flatpak وNixpkgs وGoogle Play وAppImageHub جاهزة في `packaging/`؛ وF-Droid قيد المراجعة، وحزم PPA وCOPR وAUR والإصدارات مؤتمتة.

<a id="usage"></a>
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
orbiscreen start                              # تشغيل باكتشاف البيئة تلقائيا ً
orbiscreen start --width 1920 --height 1080 --fps 60
orbiscreen display set 1920x1080@60            # تثبيت دقة العرض
orbiscreen doctor                             # التشخيص
orbiscreen doctor --fix                       # تثبيت الاعتماديات الناقصة
orbiscreen pair list                          # مراجعة طلبات اقتران الأجهزة
orbiscreen pair approve                       # قبول أحدث طلب اقتران
orbiscreen profile list                       # عرض ملفات تعريف العرض المحفوظة
orbiscreen profile save Desk                  # حفظ تخطيط العرض الافتراضي الحالي
orbiscreen profile mirror Drawing --source primary
orbiscreen profile apply Desk                 # تبديل الجهاز النشط إلى ملف تعريف
orbiscreen stop                               # إيقاف الخدمة الجارية
orbiscreen update                             # التحقق من توفر إصدار أحدث
orbiscreen update --json                      # نفس الفحص بصيغة آلية
```

شغّل `orbiscreen version` أو `orbiscreen update` لمعرفة ما إذا توفر إصدار أحدث.
عيّن `ORBISCREEN_NO_UPDATE_CHECK=1` لتعطيل الفحص في البيئات دون اتصال.

</div>

<div dir="ltr" align="left">

يُختار المرمِّز من ملف الإعدادات لا من سطر الأوامر:

```toml
[encode]
preferred_encoder = "auto"   # auto أو nvenc أو vaapi أو x264
```

</div>

افتح تطبيق Android واختر المضيف المكتشف، ثم أدخل توكن الجلسة (يصل عبر mDNS أو يُقرأ بأمر <code dir="ltr">orbiscreen doctor</code>).

### ملفات تعريف العرض (Display Profiles)

على KDE Plasma Wayland (عروض KWin المستقلة لكل عميل)، يستطيع Orbiscreen حفظ ملفات تعريف لكل جهاز: الوضع (`extended` أو `mirror`)، الدقة ومعدل التحديث، التكبير، الدوران، وموضع الشاشة الافتراضية نسبةً إلى شاشة فيزيائية مرجعية. تُخزَّن بصمة للجهاز وبصمة لتخطيط شاشات المضيف بحيث يُطبَّق الملف المطابق تلقائياً عند اتصال الجهاز مجدداً. يمكن إدارة الملفات من واجهة الهوست (العرض ← ملفات تعريف العرض) أو الطرفية أو اختيارها من إعدادات تطبيق أندرويد والويب. تُخزَّن في `~/.config/orbiscreen/profiles.toml`.

<div dir="ltr" align="left">

```bash
orbiscreen profile save Portable --no-auto
orbiscreen profile mirror Drawing --source eDP-1
orbiscreen profile list
orbiscreen profile apply Portable
```

</div>

ملفات تعريف المرآة تستخدم نسخ مخرجات KWin (`kscreen-doctor output.<virtual>.mirror.<source>`) وتتطلب KDE Plasma 6.7 أو أحدث. باقي بيئات سطح المكتب (GNOME/portal وevdi وwlroots وX11) لا تدعمها وتعيد `profiles_unsupported`. يمكن حذف الملفات أو إعادة تسميتها عبر `orbiscreen profile delete` و`orbiscreen profile rename`.

### خيارات نافذة سطح المكتب

تستخدم واجهة الهوست إطار Orbiscreen المخصص الدائري افتراضياً، لكنها تنتقل تلقائياً إلى إطار سطح المكتب الأصلي عند اكتشاف مدير نوافذ مبلط أو سكربت تبلط في KDE مثل Krohnkite أو Polonium أو Sway أو Hyprland أو Niri. افتح قائمة **المزيد** `...` ثم **النافذة** لتجاوز الاختيار يدوياً:

- **استخدام إطار النظام**: يلغي الشريط المخصص والظل والهوامش المستديرة ويستخدم تزيين سطح المكتب الأصلي. يُفعَّل تلقائياً في بيئات التبليط لتلتصق النوافذ المبلطة بلا فراغات.
يحافظ الشريط المخصص على أزرار النافذة في اليمين في الواجهة الإنجليزية، وتنعكس إلى اليسار في الواجهات من اليمين إلى اليسار مثل العربية. يُحفظ خيار إطار النافذة في `~/.config/orbiscreen/gui.json` ويُطبَّق فوراً دون إعادة تشغيل الواجهة، ويتبع الشريط والقائمة لغة الواجهة.

### إطفاء شاشة أندرويد عند نوم الهوست

عند قفل جلسة الهوست أو خمولها أو تعليق النظام (يُكتشف عبر logind `Lock`/`IdleHint`/`PrepareForSleep` وواجهة ScreenSaver في freedesktop)، تستطيع أجهزة أندرويد المتصلة تعتيم شاشتها: يغطي التطبيق الشاشة بالأسود ويضبط سطوع النافذة على 0 ويمنع اللمس/القلم مع إبقاء البث والـ Surface نشطين. عند عودة الهوست للنشاط يُرفع الغطاء ويُستعاد السطوع ويعود البث فوراً (مع إعادة الاتصال إن كان الهوست قد عُلّق). يمكن التحكم بذلك من إعدادات تطبيق أندرويد ← جلسة العرض ← **إطفاء الشاشة عند نوم الهوست** (مفعّل افتراضياً).

لا يسمح أندرويد لتطبيق عادي بإطفاء اللوحة عتادياً دون قفل الجهاز، لذلك يُستخدم غطاء أسود وسطوع 0: على شاشات AMOLED تبدو الشاشة مطفأة، بينما تبقى الإضاءة الخلفية على LCD بأدنى حد. نقطة النهاية `/api/host-state` تعرض حالة الهوست للعملاء المصرح لهم؛ والهوست القديم يعيد 404 فيتعامل التطبيق معه كهوست نشط.

<a id="faq"></a>
## الأسئلة الشائعة

<div dir="rtl">

<details>
<summary><b>هل هي شاشة ممتدة حقيقية أم تكرار للشاشة؟</b></summary>
<br>
شاشة افتراضية مستقلة توضع بجوار شاشاتك الفعلية؛ يمكن سحب النوافذ إليها وضبط دقتها حتى 7680×4320 (‏8K).
</details>

<details>
<summary><b>هل يعمل على Wayland بدون صلاحيات root؟</b></summary>
<br>
على KDE Plasma وبيئات wlroots ينشئ مديرُ النوافذ الشاشةَ الافتراضية بنفسه، بلا root وبلا وحدة نواة. على GNOME وCOSMIC وX11 توفر وحدة النواة EVDI الشاشة الافتراضية.
</details>

<details>
<summary><b>هل يمكن الرسم بالقلم في Krita أو GIMP؟</b></summary>
<br>
يُحقن ضغط القلم (حتى 4095 مستوى) وزاوية الميلان والتحليق كلوح رقمي في نواة Linux عبر <code dir="ltr">uinput</code>، فترى التطبيقات جهاز رسم حقيقيا ً.
</details>

<details>
<summary><b>هل يمكن الاتصال عبر كابل USB بدل الشبكة؟</b></summary>
<br>
موّصل الكابل واقبل حوار إذن الملحق، فينتقل الجهاز إلى وضع Android Open Accessory ويبث H.264 على قنوات USB Bulk. لا حاجة لتفعيل تصحيح USB ولا <code dir="ltr">adb reverse</code>.
</details>

<details>
<summary><b>كم يبلغ زمن الاستجابة؟</b></summary>
<br>
على شبكة 5GHz مع ترميز عتادي يقيس المشروع 2 إلى 4 ms بين إرسال المضيف وتجميع العميل؛ أما زمن الشاشة الكامل فيتراوح عادة بين 25 و40 ms.
</details>

</div>

<a id="documentation"></a>
## التوثيق

<div dir="rtl" align="right">

توجد هذه الأدلة أيضا على [orbiscreen.com/docs](https://orbiscreen.com/docs) مع البحث وتبديل اللغة ونسخ Markdown لكل صفحة. وللإبلاغ عن مشكلة أو طرح سؤال افتح [GitHub Issue](https://github.com/shadow-x78/orbiscreen/issues).

| الوثيقة | الوصف |
| :--- | :--- |
| [DE_SUPPORT_AR.md](docs/DE_SUPPORT_AR.md) | دعم بيئات سطح المكتب وخطط الالتقاط |
| [TROUBLESHOOTING_AR.md](docs/TROUBLESHOOTING_AR.md) | استكشاف الأخطاء الشائعة وإصلاحها |
| [CONTRIBUTING.md](CONTRIBUTING.md) | دليل المساهمة وسير العمل والكوميتات وعملية الإصدار |

### اصطلاحات الكوميت والإصدار

يبدأ عنوان كل كوميت بـ `orbiscreen | `:

- تغيير عادي: `orbiscreen | <type>: <summary>`
- كوميت الإصدار: `orbiscreen | vX.Y.Z | <type>: <summary>` (أضف `(#issue)` عند وجوده)

الأنواع المسموحة: `feat` و`fix` و`chore` و`docs` و`build` و`refactor` و`test`. فعّل الـ hook المحلي مرة واحدة لكل نسخة عبر `git config core.hooksPath .githooks`، وتتحقق CI من القاعدة نفسها للكوميتات الجديدة.

كل إصدار كوميت واحد على `main` يحتوي رفع الإصدار والسجل والـ metainfo والـ checksums وتحديث Flatpak المعتمد على الوسم. لا تدفع كوميت metadata إضافياً بعد كوميت الإصدار: مانيفست Flatpak داخل المستودع يتبع وسم الإصدار، وhash مصدر Nix يُضاف فقط في نسخة تقديم Nixpkgs الخارجية.

</div>

<a id="license"></a>
## الرخصة

مرخّص تحت [رخصة GPL-3.0](LICENSE).

---

<div align="center">

بُني بواسطة <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[سجل التغييرات](CHANGELOG.md) ·
[الأمان](SECURITY.md)

<sub>&copy; 2026 Orbiscreen</sub>

</div>
