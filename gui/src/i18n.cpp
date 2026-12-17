// Orbiscreen - Qt GUI localization (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include "i18n.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

namespace {

const QHash<QString, QString> &english()
{
    static const QHash<QString, QString> map = {
        {QStringLiteral("tabConnect"), QStringLiteral("Connect")},
        {QStringLiteral("tabDisplay"), QStringLiteral("Display & Input")},
        {QStringLiteral("tabDoctor"), QStringLiteral("Doctor")},
        {QStringLiteral("modeWifi"), QStringLiteral("Wi-Fi Wireless")},
        {QStringLiteral("ready"), QStringLiteral("Ready")},
        {QStringLiteral("streaming"), QStringLiteral("Streaming")},
        {QStringLiteral("stopped"), QStringLiteral("Stopped")},
        {QStringLiteral("statusTitle"), QStringLiteral("Virtual Display")},
        {QStringLiteral("statusReadyHeadline"), QStringLiteral("Ready to Stream")},
        {QStringLiteral("statusReadySubtitle"),
         QStringLiteral("Open Orbiscreen on your Android tablet or phone to connect as a second display.")},
        {QStringLiteral("statusStreamingHeadline"), QStringLiteral("Streaming Active")},
        {QStringLiteral("statusStreamingSubtitle"),
         QStringLiteral("Streaming to the connected device with ultra-low-latency hardware encoding.")},
        {QStringLiteral("statusOfflineHeadline"), QStringLiteral("Virtual Display Offline")},
        {QStringLiteral("statusOfflineSubtitle"),
         QStringLiteral("Press Start Display to activate your virtual monitor.")},
        {QStringLiteral("deviceConnected"), QStringLiteral("1 device connected")},
        {QStringLiteral("devicesConnected"), QStringLiteral("{n} devices connected")},
        {QStringLiteral("noDevices"), QStringLiteral("No devices")},
        {QStringLiteral("qrPrompt"),
         QStringLiteral("Scan with Orbiscreen on your Android tablet or phone")},
        {QStringLiteral("qrPromptStopped"),
         QStringLiteral("Start the display to get a stream URL")},
        {QStringLiteral("copy"), QStringLiteral("Copy")},
        {QStringLiteral("copied"), QStringLiteral("Copied!")},
        {QStringLiteral("open"), QStringLiteral("Open")},
        {QStringLiteral("guide1"), QStringLiteral("Connect tablet & PC to Wi-Fi")},
        {QStringLiteral("guide2"), QStringLiteral("Open the app & tap Scan")},
        {QStringLiteral("guide3"), QStringLiteral("Enjoy smooth touch & stylus")},
        {QStringLiteral("startDisplay"), QStringLiteral("Start Display")},
        {QStringLiteral("stopDisplay"), QStringLiteral("Stop Display")},
        {QStringLiteral("usbTitle"), QStringLiteral("USB Connection")},
        {QStringLiteral("usbDesc"),
         QStringLiteral("Stream directly over a USB cable with hardware acceleration and zero network jitter.")},
        {QStringLiteral("usbWaiting"), QStringLiteral("Waiting for device...")},
        {QStringLiteral("usbReady"), QStringLiteral("USB Device Ready")},
        {QStringLiteral("btnOpenUsb"), QStringLiteral("Open USB Stream")},
        {QStringLiteral("usbHint1"), QStringLiteral("Connect your phone or tablet via USB.")},
        {QStringLiteral("usbHint2"),
         QStringLiteral("Select Always Allow when Android prompts for accessory permission.")},
        {QStringLiteral("resGroup"), QStringLiteral("Display Geometry")},
        {QStringLiteral("resolution"), QStringLiteral("Resolution")},
        {QStringLiteral("resDesc"), QStringLiteral("Extended desktop virtual canvas dimensions")},
        {QStringLiteral("framerate"), QStringLiteral("Framerate")},
        {QStringLiteral("fpsDesc"), QStringLiteral("Target display refresh frequency")},
        {QStringLiteral("encoder"), QStringLiteral("Hardware Encoder")},
        {QStringLiteral("inputGroup"), QStringLiteral("Touch & Input")},
        {QStringLiteral("touchScreen"), QStringLiteral("Direct Multitouch Screen")},
        {QStringLiteral("touchDesc"), QStringLiteral("Inject Android touches via kernel uinput slots")},
        {QStringLiteral("stylus"), QStringLiteral("Stylus Digitizer (Pressure & Tilt)")},
        {QStringLiteral("stylusDesc"),
         QStringLiteral("Support pressure sensitivity for Krita, GIMP & notes")},
        {QStringLiteral("systemGroup"), QStringLiteral("System Integration")},
        {QStringLiteral("autostart"), QStringLiteral("Launch on Desktop Login")},
        {QStringLiteral("autostartDesc"), QStringLiteral("Start the Orbiscreen daemon at login")},
        {QStringLiteral("doctorTitle"), QStringLiteral("System diagnostics")},
        {QStringLiteral("doctorResults"), QStringLiteral("Diagnostic Results")},
        {QStringLiteral("doctorDesc"),
         QStringLiteral("Check the display server, hardware encoding & device permissions")},
        {QStringLiteral("scan"), QStringLiteral("Scan")},
        {QStringLiteral("autoFix"), QStringLiteral("Auto-Fix")},
        {QStringLiteral("checking"), QStringLiteral("Checking...")},
        {QStringLiteral("fixing"), QStringLiteral("Fixing...")},
        {QStringLiteral("docCompositor"), QStringLiteral("Compositor & Display Server")},
        {QStringLiteral("docBackend"), QStringLiteral("Virtual Screen Pipeline")},
        {QStringLiteral("docUinput"), QStringLiteral("Input Injection (/dev/uinput)")},
        {QStringLiteral("docEncoder"), QStringLiteral("Video Hardware Acceleration")},
        {QStringLiteral("portsTitle"), QStringLiteral("Network Ports")},
        {QStringLiteral("docUsb"), QStringLiteral("USB Accessory Bridge")},
        {QStringLiteral("permVerified"), QStringLiteral("Permissions Verified")},
        {QStringLiteral("permDenied"), QStringLiteral("No write access to /dev/uinput")},
        {QStringLiteral("available"), QStringLiteral("Available")},
        {QStringLiteral("notDetected"), QStringLiteral("Not detected")},
        {QStringLiteral("usbNoDevices"), QStringLiteral("No USB devices")},
        {QStringLiteral("usbPermissionDenied"),
         QStringLiteral("USB permission denied (check udev rules)")},
        {QStringLiteral("docPortsValue"),
         QStringLiteral("%1 / %2 · Signaling & UDP ready")},
        {QStringLiteral("docTipTitle"), QStringLiteral("Diagnostic Notes")},
        {QStringLiteral("docTipDesc"),
         QStringLiteral("Ensure the tablet and host share the same Wi-Fi subnet, or use a high-speed USB cable for zero-latency streaming.")},
        {QStringLiteral("connected"), QStringLiteral("Connected")},
        {QStringLiteral("restartTitle"), QStringLiteral("Restart Host Daemon")},
        {QStringLiteral("devices"), QStringLiteral("Devices")},
        {QStringLiteral("screensTitle"), QStringLiteral("Screens")},
        {QStringLiteral("screensHint"),
         QStringLiteral("Each browser tab or Android client gets its own virtual screen on KDE Plasma. Other compositors share one screen.")},
        {QStringLiteral("newScreen"), QStringLiteral("New screen")},
        {QStringLiteral("screenClose"), QStringLiteral("Close")},
        {QStringLiteral("pairingTitle"), QStringLiteral("Pairing")},
        {QStringLiteral("pairingHint"),
         QStringLiteral("Approve new devices here; paired devices can be revoked.")},
        {QStringLiteral("pairingRequests"), QStringLiteral("Pending requests")},
        {QStringLiteral("pairingApprovedWaiting"),
         QStringLiteral("Approved, waiting for the device")},
        {QStringLiteral("pairedDevices"), QStringLiteral("Paired devices")},
        {QStringLiteral("noScreens"),
         QStringLiteral("No active screens yet. Open a client or press New screen.")},
        {QStringLiteral("noPairingActivity"),
         QStringLiteral("No pending requests or paired devices.")},
        {QStringLiteral("approve"), QStringLiteral("Approve")},
        {QStringLiteral("deny"), QStringLiteral("Deny")},
        {QStringLiteral("revoke"), QStringLiteral("Revoke")},
        {QStringLiteral("refresh"), QStringLiteral("Refresh")},
        {QStringLiteral("about"), QStringLiteral("About")},
        {QStringLiteral("quit"), QStringLiteral("Quit")},
        {QStringLiteral("gettingStarted"), QStringLiteral("Getting Started")},
        {QStringLiteral("appTagline"), QStringLiteral("Low-latency extended display")},
        {QStringLiteral("download"), QStringLiteral("Download")},
        {QStringLiteral("later"), QStringLiteral("Later")},
        {QStringLiteral("menuService"), QStringLiteral("Service")},
        {QStringLiteral("menuView"), QStringLiteral("View")},
        {QStringLiteral("menuLanguage"), QStringLiteral("Language")},
        {QStringLiteral("menuHelp"), QStringLiteral("Help")},
        {QStringLiteral("moreOptions"), QStringLiteral("More options")},
        {QStringLiteral("actionCheckUpdates"), QStringLiteral("Check for Updates")},
        {QStringLiteral("updateAvailable"), QStringLiteral("Update %1 available (installed %2)")},
        {QStringLiteral("actionRefresh"), QStringLiteral("Refresh")},
        {QStringLiteral("actionOpenDashboard"), QStringLiteral("Open Dashboard")},
        {QStringLiteral("resolutionApply"), QStringLiteral("Apply")},
        {QStringLiteral("applying"), QStringLiteral("Applying...")},
        {QStringLiteral("doctorNoReport"), QStringLiteral("Run a scan to populate diagnostics.")},
        {QStringLiteral("toastRestart"), QStringLiteral("Restarting host daemon...")},
        {QStringLiteral("toastRestartDone"), QStringLiteral("Daemon restarted successfully")},
        {QStringLiteral("toastStarted"), QStringLiteral("Extended display started")},
        {QStringLiteral("toastStopped"), QStringLiteral("Extended display stopped")},
        {QStringLiteral("toastCopied"), QStringLiteral("Stream URL copied to clipboard")},
        {QStringLiteral("toastDoctorFailed"), QStringLiteral("Doctor check failed")},
        {QStringLiteral("toastFixDone"), QStringLiteral("Auto-fix routine finished")},
        {QStringLiteral("toastFixFailed"), QStringLiteral("Auto-fix failed")},
        {QStringLiteral("toastSetFailed"), QStringLiteral("Failed to apply display settings")},
        {QStringLiteral("toastAutostartFailed"), QStringLiteral("Failed to update autostart")},
        {QStringLiteral("displaySubtitle"), QStringLiteral("Extended desktop canvas.")},
        {QStringLiteral("displaySubtitleWithDesktop"),
         QStringLiteral("Extended desktop canvas on %1.")},
        {QStringLiteral("displayApplyingTitle"), QStringLiteral("Applying Changes")},
        {QStringLiteral("resolutionApplying"), QStringLiteral("Applying...")},
        {QStringLiteral("doctorEmptySubtitle"),
         QStringLiteral("Run a scan to check compositor, pipeline, input, encoder and ports.")},
        {QStringLiteral("doctorScanningHeadline"), QStringLiteral("Running diagnostics...")},
        {QStringLiteral("doctorScanningSubtitle"),
         QStringLiteral("Checking display server, input, encoder and USB.")},
        {QStringLiteral("doctorFixingHeadline"), QStringLiteral("Applying fixes...")},
        {QStringLiteral("doctorFixingSubtitle"),
         QStringLiteral("Applying automatic fixes and checking the result.")},
        {QStringLiteral("doctorAllPassed"), QStringLiteral("All 6 checks passed")},
        {QStringLiteral("doctorAllPassedSubtitle"),
         QStringLiteral("Everything needed for streaming looks healthy.")},
        {QStringLiteral("doctorChecksPassed"), QStringLiteral("%1 of 6 checks passed")},
        {QStringLiteral("doctorOneWarning"),
         QStringLiteral("One warning needs attention: %1.")},
        {QStringLiteral("doctorWarningsCount"),
         QStringLiteral("%1 warnings need attention.")},
        {QStringLiteral("passed"), QStringLiteral("Passed")},
        {QStringLiteral("warnings"), QStringLiteral("Warnings")},
        {QStringLiteral("noteBackend"),
         QStringLiteral("Virtual Screen Pipeline: no healthy capture backend was found. Check the compositor backend, then run Auto-Fix or scan again.")},
        {QStringLiteral("noteUinput"),
         QStringLiteral("Input Injection: the daemon cannot write to /dev/uinput. Check the udev rule or run Auto-Fix, then sign out and back in.")},
        {QStringLiteral("noteEncoder"),
         QStringLiteral("Video Hardware Acceleration: no working hardware encoder was detected. Install the GStreamer encoder plugins for your GPU and scan again.")},
        {QStringLiteral("noteUsbPermission"),
         QStringLiteral("USB Accessory Bridge: permission was denied. Reconnect the device, accept the Android accessory prompt, and verify the udev rules.")},
        {QStringLiteral("noteUsb"),
         QStringLiteral("USB Accessory Bridge: no USB device is ready. Connect an Android device with USB debugging or use Wi-Fi instead.")},
        {QStringLiteral("aboutDescription"),
         QStringLiteral("Stream a virtual display to Android devices.")},
        {QStringLiteral("close"), QStringLiteral("Close")},
        {QStringLiteral("windowMinimize"), QStringLiteral("Minimize")},
        {QStringLiteral("windowMaximize"), QStringLiteral("Maximize")},
        {QStringLiteral("windowRestore"), QStringLiteral("Restore")},
        {QStringLiteral("windowClose"), QStringLiteral("Close")},
        {QStringLiteral("profilesTitle"), QStringLiteral("Display Profiles")},
        {QStringLiteral("profileNew"), QStringLiteral("New Profile")},
        {QStringLiteral("profileSaveCurrent"), QStringLiteral("Save Current Layout")},
        {QStringLiteral("profilesUnsupported"),
         QStringLiteral("Display profiles require KDE Plasma Wayland.")},
        {QStringLiteral("profilesEmpty"),
         QStringLiteral("No display profiles yet. Connect a device and save its layout.")},
        {QStringLiteral("profileRename"), QStringLiteral("Rename")},
        {QStringLiteral("profileMirrorOf"), QStringLiteral("Mirror of %1")},
        {QStringLiteral("profileRightOf"), QStringLiteral("right of %1")},
        {QStringLiteral("profileBelowOf"), QStringLiteral("below %1")},
        {QStringLiteral("profileLeftOf"), QStringLiteral("left of %1")},
        {QStringLiteral("profileAboveOf"), QStringLiteral("above %1")},
        {QStringLiteral("profileSaveNoSession"),
         QStringLiteral("Save the current layout after a device connects")},
        {QStringLiteral("menuWindow"), QStringLiteral("Window")},
        {QStringLiteral("windowUseSystemFrame"), QStringLiteral("Use System Window Frame")},
        {QStringLiteral("windowControlsOnLeft"), QStringLiteral("Window Controls on Left")},
        {QStringLiteral("profileApply"), QStringLiteral("Apply")},
        {QStringLiteral("profileDelete"), QStringLiteral("Delete")},
        {QStringLiteral("profileActive"), QStringLiteral("Active")},
        {QStringLiteral("profileAuto"), QStringLiteral("Auto")},
        {QStringLiteral("profileMirror"), QStringLiteral("Mirror")},
        {QStringLiteral("profileExtended"), QStringLiteral("Extended")},
        {QStringLiteral("profileSaveDialogTitle"), QStringLiteral("Save Current Layout")},
        {QStringLiteral("profileNameLabel"), QStringLiteral("Profile name")},
        {QStringLiteral("profileAutoLabel"),
         QStringLiteral("Use automatically when this monitor layout matches")},
        {QStringLiteral("profileCancel"), QStringLiteral("Cancel")},
        {QStringLiteral("profileSave"), QStringLiteral("Save")},
        {QStringLiteral("profileNewDialogTitle"), QStringLiteral("New Display Profile")},
        {QStringLiteral("profileCreate"), QStringLiteral("Create")},
        {QStringLiteral("profileNoSession"),
         QStringLiteral("Connect a device first to create a profile for it.")},
    };
    return map;
}

const QHash<QString, QString> &arabic()
{
    static const QHash<QString, QString> map = {
        {QStringLiteral("tabConnect"), QStringLiteral("الاتصال")},
        {QStringLiteral("tabDisplay"), QStringLiteral("الشاشة والإدخال")},
        {QStringLiteral("tabDoctor"), QStringLiteral("الفحص")},
        {QStringLiteral("modeWifi"), QStringLiteral("واي فاي")},
        {QStringLiteral("ready"), QStringLiteral("جاهز")},
        {QStringLiteral("streaming"), QStringLiteral("جارِ البث")},
        {QStringLiteral("stopped"), QStringLiteral("متوقف")},
        {QStringLiteral("statusTitle"), QStringLiteral("الشاشة الافتراضية")},
        {QStringLiteral("statusReadyHeadline"), QStringLiteral("جاهز للاتصال والبث")},
        {QStringLiteral("statusReadySubtitle"),
         QStringLiteral("افتح تطبيق Orbiscreen على جهاز الأندرويد للاتصال كشاشة ثانية.")},
        {QStringLiteral("statusStreamingHeadline"), QStringLiteral("البث نشط الآن")},
        {QStringLiteral("statusStreamingSubtitle"),
         QStringLiteral("يتم البث المباشر للجهاز المتصل بترميز عتادي وزمن استجابة فائق السرعة.")},
        {QStringLiteral("statusOfflineHeadline"), QStringLiteral("الشاشة الافتراضية متوقفة")},
        {QStringLiteral("statusOfflineSubtitle"),
         QStringLiteral("اضغط زر بدء العرض لتفعيل الشاشة الافتراضية.")},
        {QStringLiteral("deviceConnected"), QStringLiteral("جهاز واحد متصل")},
        {QStringLiteral("devicesConnected"), QStringLiteral("{n} أجهزة متصلة")},
        {QStringLiteral("noDevices"), QStringLiteral("لا توجد أجهزة")},
        {QStringLiteral("qrPrompt"),
         QStringLiteral("امسح الرمز بواسطة تطبيق Orbiscreen على جهاز الأندرويد")},
        {QStringLiteral("qrPromptStopped"),
         QStringLiteral("ابدأ العرض للحصول على رابط البث")},
        {QStringLiteral("copy"), QStringLiteral("نسخ")},
        {QStringLiteral("copied"), QStringLiteral("تم النسخ!")},
        {QStringLiteral("open"), QStringLiteral("فتح")},
        {QStringLiteral("guide1"), QStringLiteral("اربط الجهاز والحاسوب بشبكة الواي فاي")},
        {QStringLiteral("guide2"), QStringLiteral("افتح التطبيق واضغط مسح")},
        {QStringLiteral("guide3"), QStringLiteral("استمتع بلمس وقلم رقمي سلسين")},
        {QStringLiteral("startDisplay"), QStringLiteral("بدء العرض")},
        {QStringLiteral("stopDisplay"), QStringLiteral("إيقاف العرض")},
        {QStringLiteral("usbTitle"), QStringLiteral("اتصال USB")},
        {QStringLiteral("usbDesc"),
         QStringLiteral("بث مباشر عبر كابل USB مع تسريع عتادي وبدون تشويش الشبكة.")},
        {QStringLiteral("usbWaiting"), QStringLiteral("في انتظار توصيل الجهاز...")},
        {QStringLiteral("usbReady"), QStringLiteral("جهاز USB جاهز")},
        {QStringLiteral("btnOpenUsb"), QStringLiteral("فتح بث USB")},
        {QStringLiteral("usbHint1"), QStringLiteral("صِل هاتفك أو جهازك اللوحي بكابل USB.")},
        {QStringLiteral("usbHint2"),
         QStringLiteral("اختر السماح دائماً عند ظهور تنبيه الملحق على الأندرويد.")},
        {QStringLiteral("resGroup"), QStringLiteral("أبعاد الشاشة")},
        {QStringLiteral("resolution"), QStringLiteral("الدقة")},
        {QStringLiteral("resDesc"), QStringLiteral("أبعاد الشاشة الافتراضية الموسعة لسطح المكتب")},
        {QStringLiteral("framerate"), QStringLiteral("معدل التحديث")},
        {QStringLiteral("fpsDesc"), QStringLiteral("تردد تحديث الإطارات للشاشة")},
        {QStringLiteral("encoder"), QStringLiteral("المرمّز العتادي")},
        {QStringLiteral("inputGroup"), QStringLiteral("اللمس والإدخال")},
        {QStringLiteral("touchScreen"), QStringLiteral("شاشة اللمس المتعدد المباشر")},
        {QStringLiteral("touchDesc"), QStringLiteral("تمرير اللمسات عبر أنوية uinput في لينكس")},
        {QStringLiteral("stylus"), QStringLiteral("دعم القلم الرقمي (الضغط والميلان)")},
        {QStringLiteral("stylusDesc"),
         QStringLiteral("حساسية الضغط لتطبيقات الرسم مثل Krita والملاحظات")},
        {QStringLiteral("systemGroup"), QStringLiteral("تكامل النظام")},
        {QStringLiteral("autostart"), QStringLiteral("تشغيل تلقائي عند بدء التشغيل")},
        {QStringLiteral("autostartDesc"), QStringLiteral("بدء الخدمة الخلفية تلقائياً عند تسجيل الدخول")},
        {QStringLiteral("doctorTitle"), QStringLiteral("تشخيص النظام")},
        {QStringLiteral("doctorResults"), QStringLiteral("نتائج الفحص")},
        {QStringLiteral("doctorDesc"),
         QStringLiteral("فحص خادم العرض، ومسرعات الفيديو، وصلاحيات النظام")},
        {QStringLiteral("scan"), QStringLiteral("فحص الآن")},
        {QStringLiteral("autoFix"), QStringLiteral("إصلاح تلقائي")},
        {QStringLiteral("checking"), QStringLiteral("جارِ الفحص...")},
        {QStringLiteral("fixing"), QStringLiteral("جارِ الإصلاح...")},
        {QStringLiteral("docCompositor"), QStringLiteral("مدير النوافذ وخادم العرض")},
        {QStringLiteral("docBackend"), QStringLiteral("مسار الشاشة الافتراضية")},
        {QStringLiteral("docUinput"), QStringLiteral("وحدة حقن الإدخال (/dev/uinput)")},
        {QStringLiteral("docEncoder"), QStringLiteral("تسريع الفيديو العتادي")},
        {QStringLiteral("portsTitle"), QStringLiteral("منافذ الشبكة")},
        {QStringLiteral("docUsb"), QStringLiteral("جسر ملحقات USB")},
        {QStringLiteral("permVerified"), QStringLiteral("الصلاحيات مؤكدة")},
        {QStringLiteral("permDenied"), QStringLiteral("لا توجد صلاحية كتابة إلى /dev/uinput")},
        {QStringLiteral("available"), QStringLiteral("متوفر")},
        {QStringLiteral("notDetected"), QStringLiteral("غير مكتشف")},
        {QStringLiteral("usbNoDevices"), QStringLiteral("لا توجد أجهزة USB")},
        {QStringLiteral("usbPermissionDenied"), QStringLiteral("تم رفض صلاحية USB (راجع قواعد udev)")},
        {QStringLiteral("docPortsValue"),
         QStringLiteral("جاهزة (TCP %1 · UDP %2)")},
        {QStringLiteral("docTipTitle"), QStringLiteral("ملاحظات الفحص")},
        {QStringLiteral("docTipDesc"),
         QStringLiteral("تأكد من وجود جهازك والكمبيوتر على نفس الشبكة المحلية، أو استخدم كابل USB مباشر لأقل زمن استجابة ممكن.")},
        {QStringLiteral("connected"), QStringLiteral("متصل")},
        {QStringLiteral("restartTitle"), QStringLiteral("إعادة تشغيل الخدمة")},
        {QStringLiteral("devices"), QStringLiteral("الأجهزة")},
        {QStringLiteral("screensTitle"), QStringLiteral("الشاشات")},
        {QStringLiteral("screensHint"),
         QStringLiteral("كل تبويب متصفح أو عميل أندرويد يحصل على شاشة افتراضية خاصة على KDE Plasma. بقية البيئات تشترك في شاشة واحدة.")},
        {QStringLiteral("newScreen"), QStringLiteral("شاشة جديدة")},
        {QStringLiteral("screenClose"), QStringLiteral("إغلاق")},
        {QStringLiteral("pairingTitle"), QStringLiteral("الاقتران")},
        {QStringLiteral("pairingHint"),
         QStringLiteral("وافق على الأجهزة الجديدة هنا، ويمكنك إلغاء اقتران الأجهزة المقترنة.")},
        {QStringLiteral("pairingRequests"), QStringLiteral("طلبات معلقة")},
        {QStringLiteral("pairingApprovedWaiting"),
         QStringLiteral("تمت الموافقة، في انتظار الجهاز")},
        {QStringLiteral("pairedDevices"), QStringLiteral("أجهزة مقترنة")},
        {QStringLiteral("noScreens"), QStringLiteral("لا توجد شاشات نشطة بعد.")},
        {QStringLiteral("noPairingActivity"),
         QStringLiteral("لا توجد طلبات اقتران أو أجهزة مقترنة.")},
        {QStringLiteral("approve"), QStringLiteral("موافقة")},
        {QStringLiteral("deny"), QStringLiteral("رفض")},
        {QStringLiteral("revoke"), QStringLiteral("إلغاء الاقتران")},
        {QStringLiteral("refresh"), QStringLiteral("تحديث")},
        {QStringLiteral("about"), QStringLiteral("حول")},
        {QStringLiteral("quit"), QStringLiteral("خروج")},
        {QStringLiteral("gettingStarted"), QStringLiteral("ابدأ الاستخدام")},
        {QStringLiteral("appTagline"), QStringLiteral("شاشة موسعة بزمن استجابة منخفض")},
        {QStringLiteral("download"), QStringLiteral("تنزيل")},
        {QStringLiteral("later"), QStringLiteral("لاحقاً")},
        {QStringLiteral("menuService"), QStringLiteral("الخدمة")},
        {QStringLiteral("menuView"), QStringLiteral("عرض")},
        {QStringLiteral("menuLanguage"), QStringLiteral("اللغة")},
        {QStringLiteral("menuHelp"), QStringLiteral("مساعدة")},
        {QStringLiteral("moreOptions"), QStringLiteral("خيارات إضافية")},
        {QStringLiteral("actionCheckUpdates"), QStringLiteral("التحقق من التحديثات")},
        {QStringLiteral("updateAvailable"), QStringLiteral("يتوفر تحديث %1 (المثبت %2)")},
        {QStringLiteral("actionRefresh"), QStringLiteral("تحديث")},
        {QStringLiteral("actionOpenDashboard"), QStringLiteral("فتح لوحة التحكم")},
        {QStringLiteral("resolutionApply"), QStringLiteral("تطبيق")},
        {QStringLiteral("applying"), QStringLiteral("جارِ التطبيق...")},
        {QStringLiteral("doctorNoReport"), QStringLiteral("شغّل الفحص لعرض النتائج.")},
        {QStringLiteral("toastRestart"), QStringLiteral("جارِ إعادة تشغيل الخدمة...")},
        {QStringLiteral("toastRestartDone"), QStringLiteral("تمت إعادة تشغيل الخدمة بنجاح")},
        {QStringLiteral("toastStarted"), QStringLiteral("تم بدء الشاشة الموسعة")},
        {QStringLiteral("toastStopped"), QStringLiteral("تم إيقاف الشاشة الموسعة")},
        {QStringLiteral("toastCopied"), QStringLiteral("تم نسخ رابط البث إلى الحافظة")},
        {QStringLiteral("toastDoctorFailed"), QStringLiteral("فشل تشغيل الفحص")},
        {QStringLiteral("toastFixDone"), QStringLiteral("انتهى الإصلاح التلقائي")},
        {QStringLiteral("toastFixFailed"), QStringLiteral("فشل الإصلاح التلقائي")},
        {QStringLiteral("toastSetFailed"), QStringLiteral("فشل تطبيق إعدادات الشاشة")},
        {QStringLiteral("toastAutostartFailed"), QStringLiteral("فشل تحديث التشغيل التلقائي")},
        {QStringLiteral("displaySubtitle"), QStringLiteral("شاشة سطح مكتب موسعة.")},
        {QStringLiteral("displaySubtitleWithDesktop"),
         QStringLiteral("شاشة سطح مكتب موسعة على %1.")},
        {QStringLiteral("displayApplyingTitle"), QStringLiteral("تطبيق التغييرات")},
        {QStringLiteral("resolutionApplying"), QStringLiteral("جارِ التطبيق...")},
        {QStringLiteral("doctorEmptySubtitle"),
         QStringLiteral("شغّل الفحص للتحقق من مدير العرض والمسار والإدخال والمرمّز والمنافذ.")},
        {QStringLiteral("doctorScanningHeadline"), QStringLiteral("جارِ تشغيل الفحص...")},
        {QStringLiteral("doctorScanningSubtitle"),
         QStringLiteral("جارِ التحقق من مدير العرض والمسار والإدخال والمرمّز والمنافذ.")},
        {QStringLiteral("doctorFixingHeadline"), QStringLiteral("جارِ تطبيق الإصلاحات...")},
        {QStringLiteral("doctorFixingSubtitle"),
         QStringLiteral("جارِ تطبيق الإصلاحات التلقائية والتحقق من النتيجة.")},
        {QStringLiteral("doctorAllPassed"), QStringLiteral("نجحت الفحوص الستة كلها")},
        {QStringLiteral("doctorAllPassedSubtitle"),
         QStringLiteral("كل ما تحتاجه للبث يبدو سليماً.")},
        {QStringLiteral("doctorChecksPassed"), QStringLiteral("نجحت %1 من 6 فحوص")},
        {QStringLiteral("doctorOneWarning"),
         QStringLiteral("تحذير واحد يحتاج إلى انتباه: %1.")},
        {QStringLiteral("doctorWarningsCount"),
         QStringLiteral("هناك %1 تحذيرات تحتاج انتباهك.")},
        {QStringLiteral("passed"), QStringLiteral("ناجحة")},
        {QStringLiteral("warnings"), QStringLiteral("تحذيرات")},
        {QStringLiteral("noteBackend"),
         QStringLiteral("مسار الشاشة الافتراضية: لم يُعثر على خلفية التقاط سليمة. راجع خلفية مدير العرض ثم شغّل الإصلاح التلقائي أو أعد الفحص.")},
        {QStringLiteral("noteUinput"),
         QStringLiteral("حقن الإدخال: الخدمة لا تستطيع الكتابة إلى /dev/uinput. راجع قاعدة udev أو شغّل الإصلاح التلقائي ثم أعد تسجيل الدخول.")},
        {QStringLiteral("noteEncoder"),
         QStringLiteral("تسريع الفيديو العتادي: لم يُعثر على مرمّز عتادي يعمل. ثبّت إضافات GStreamer لكرت الرسومات ثم أعد الفحص.")},
        {QStringLiteral("noteUsbPermission"),
         QStringLiteral("جسر ملحقات USB: تم رفض الإذن. أعد توصيل الجهاز ووافق على طلب الملحق في أندرويد وتحقق من قواعد udev.")},
        {QStringLiteral("noteUsb"),
         QStringLiteral("جسر ملحقات USB: لا يوجد جهاز USB جاهز. صِل جهاز أندرويد بتصحيح USB أو استخدم الواي فاي بدلاً منه.")},
        {QStringLiteral("aboutDescription"),
         QStringLiteral("بث شاشة افتراضية إلى أجهزة أندرويد.")},
        {QStringLiteral("close"), QStringLiteral("إغلاق")},
        {QStringLiteral("windowMinimize"), QStringLiteral("تصغير")},
        {QStringLiteral("windowMaximize"), QStringLiteral("تكبير")},
        {QStringLiteral("windowRestore"), QStringLiteral("استعادة")},
        {QStringLiteral("windowClose"), QStringLiteral("إغلاق")},
        {QStringLiteral("profilesTitle"), QStringLiteral("بروفايلات العرض")},
        {QStringLiteral("profileNew"), QStringLiteral("بروفايل جديد")},
        {QStringLiteral("profileSaveCurrent"), QStringLiteral("حفظ التخطيط الحالي")},
        {QStringLiteral("profilesUnsupported"),
         QStringLiteral("ملفات تعريف العرض تتطلب KDE Plasma Wayland.")},
        {QStringLiteral("profilesEmpty"),
         QStringLiteral("لا توجد ملفات تعريف بعد. صِل جهازاً واحفظ تخطيطه.")},
        {QStringLiteral("profileRename"), QStringLiteral("إعادة تسمية")},
        {QStringLiteral("profileMirrorOf"), QStringLiteral("مرآة %1")},
        {QStringLiteral("profileRightOf"), QStringLiteral("يمين %1")},
        {QStringLiteral("profileBelowOf"), QStringLiteral("أسفل %1")},
        {QStringLiteral("profileLeftOf"), QStringLiteral("يسار %1")},
        {QStringLiteral("profileAboveOf"), QStringLiteral("فوق %1")},
        {QStringLiteral("profileSaveNoSession"),
         QStringLiteral("احفظ التخطيط الحالي بعد اتصال جهاز")},
        {QStringLiteral("menuWindow"), QStringLiteral("النافذة")},
        {QStringLiteral("windowUseSystemFrame"), QStringLiteral("استخدام إطار النظام")},
        {QStringLiteral("windowControlsOnLeft"), QStringLiteral("أزرار النافذة على اليسار")},
        {QStringLiteral("profileApply"), QStringLiteral("تطبيق")},
        {QStringLiteral("profileDelete"), QStringLiteral("حذف")},
        {QStringLiteral("profileActive"), QStringLiteral("نشط")},
        {QStringLiteral("profileAuto"), QStringLiteral("تلقائي")},
        {QStringLiteral("profileMirror"), QStringLiteral("مرآة")},
        {QStringLiteral("profileExtended"), QStringLiteral("ممتد")},
        {QStringLiteral("profileSaveDialogTitle"), QStringLiteral("حفظ التخطيط الحالي")},
        {QStringLiteral("profileNameLabel"), QStringLiteral("اسم البروفايل")},
        {QStringLiteral("profileAutoLabel"),
         QStringLiteral("استخدم تلقائياً عند تطابق تخطيط الشاشات")},
        {QStringLiteral("profileCancel"), QStringLiteral("إلغاء")},
        {QStringLiteral("profileSave"), QStringLiteral("حفظ")},
        {QStringLiteral("profileNewDialogTitle"), QStringLiteral("بروفايل عرض جديد")},
        {QStringLiteral("profileCreate"), QStringLiteral("إنشاء")},
        {QStringLiteral("profileNoSession"),
         QStringLiteral("اتصل بجهاز أولاً لإنشاء ملف تعريف له.")},
    };
    return map;
}

QString preferencesPath()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
        + QStringLiteral("/orbiscreen/gui.json");
}

}

I18n::I18n() = default;

I18n &I18n::instance()
{
    static I18n instance;
    return instance;
}

void I18n::setLang(Lang lang)
{
    m_lang = lang;
    save();
}

QString I18n::t(const QString &key) const
{
    const QHash<QString, QString> &map = m_lang == Lang::Ar ? arabic() : english();
    auto it = map.constFind(key);
    if (it != map.constEnd()) {
        return it.value();
    }
    auto fallback = english().constFind(key);
    return fallback != english().constEnd() ? fallback.value() : key;
}

QString I18n::format(const QString &key, int count) const
{
    return t(key).replace(QStringLiteral("{n}"), QString::number(count));
}

QStringList I18n::keys() const
{
    QStringList result;
    const QList<QString> keys = english().keys();
    for (const QString &key : keys) {
        result.append(key);
    }
    return result;
}

bool I18n::has(Lang lang, const QString &key) const
{
    const QHash<QString, QString> &map = lang == Lang::Ar ? arabic() : english();
    return map.contains(key);
}

void I18n::load()
{
    QFile file(preferencesPath());
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    const QJsonObject object = QJsonDocument::fromJson(file.readAll()).object();
    if (object.value(QStringLiteral("language")).toString() == QStringLiteral("ar")) {
        m_lang = Lang::Ar;
    }
}

void I18n::save() const
{
    const QString path = preferencesPath();
    QDir().mkpath(QFileInfo(path).absolutePath());
    QJsonObject object;
    {
        QFile existing(path);
        if (existing.open(QIODevice::ReadOnly)) {
            object = QJsonDocument::fromJson(existing.readAll()).object();
        }
    }
    object.insert(QStringLiteral("language"),
                  m_lang == Lang::Ar ? QStringLiteral("ar") : QStringLiteral("en"));
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return;
    }
    file.write(QJsonDocument(object).toJson(QJsonDocument::Indented));
}
