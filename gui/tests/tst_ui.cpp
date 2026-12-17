// Orbiscreen - Qt GUI interaction tests (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include <QtTest>
#include <QAction>
#include <QApplication>
#include <QDir>
#include <QImage>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSignalSpy>

#include "i18n.h"
#include "mainwindow.h"
#include "motion.h"
#include "pages/connectpage.h"
#include "pages/displaypage.h"
#include "pages/doctorpage.h"
#include "theme.h"
#include "uikit.h"

class UiTests : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void themeTokensAndFonts();
    void connectPageStates();
    void connectPageScreensAndPairings();
    void displayPageStates();
    void displayProfilesCard();
    void doctorPageStates();
    void navTabsAndWordOwnership();
    void animationsSmoke();
    void mainWindowBuilds();
    void captureSnapshotsIfRequested();
};

namespace {

DaemonStatus sampleStatus(bool running, int clients)
{
    DaemonStatus status;
    status.report.running = running;
    status.report.activeClients = clients;
    status.report.encoder = QStringLiteral("h264_vaapi");
    status.report.displayWidth = 1920;
    status.report.displayHeight = 1080;
    status.report.displayFps = 60;
    status.report.signalingPort = 8788;
    status.udpPort = 8789;
    status.localIps = {QStringLiteral("192.168.1.5")};
    return status;
}

DoctorReport sampleReport()
{
    DoctorReport report;
    report.session = QStringLiteral("wayland");
    report.compositor = QStringLiteral("KDE Plasma");
    report.currentDesktop = QStringLiteral("KDE");
    report.capturePlan = {QStringLiteral("kwin-virtual"), QStringLiteral("portal")};
    report.displayBackend = QStringLiteral("Native (KWin Virtual)");
    report.displayBackendKind = QStringLiteral("native_kwin");
    report.inputBackend = QStringLiteral("Wayland");
    report.uinputWritable = true;
    report.hasPortalOnSessionBus = true;
    report.portalOnSessionBus = true;
    report.usb.aoaReady = false;
    report.usb.permissionDenied = false;
    return report;
}

UiKit::OrbiButton *buttonWithText(QWidget *root, const QString &text)
{
    const QList<UiKit::OrbiButton *> buttons = root->findChildren<UiKit::OrbiButton *>();
    for (UiKit::OrbiButton *button : buttons) {
        if (button->text() == text) return button;
    }
    return nullptr;
}

QImage matrixImage()
{
    QImage image(21, 21, QImage::Format_Grayscale8);
    image.fill(255);
    for (int y = 0; y < 21; ++y) {
        for (int x = 0; x < 21; ++x) {
            if ((x + y) % 3 == 0) image.setPixel(x, y, 0);
        }
    }
    return image;
}

}

void UiTests::initTestCase()
{
    Motion::setEnabled(false);
    I18n::instance().setLang(Lang::En);
    Theme::apply();
}

void UiTests::themeTokensAndFonts()
{
    qputenv("ORBISCREEN_THEME", "light");
    Theme::apply();
    Theme::Colors light = Theme::colors();
    QVERIFY(!light.dark);
    QCOMPARE(light.background.name(), QStringLiteral("#f3f5f9"));
    QCOMPARE(light.surface.name(), QStringLiteral("#ffffff"));
    QCOMPARE(light.text.name(), QStringLiteral("#141a24"));
    QCOMPARE(light.muted.name(), QStringLiteral("#566179"));
    QCOMPARE(light.accent.name(), QStringLiteral("#2563eb"));
    QCOMPARE(light.success.name(), QStringLiteral("#047857"));
    QCOMPARE(light.warning.name(), QStringLiteral("#b45309"));
    QCOMPARE(light.danger.name(), QStringLiteral("#c81e1e"));
    QCOMPARE(light.accentSoft.name(), QStringLiteral("#eef3fe"));
    QCOMPARE(light.qrDark.name(), QStringLiteral("#111827"));
    QCOMPARE(light.accentText.name(), QStringLiteral("#ffffff"));

    qputenv("ORBISCREEN_THEME", "dark");
    Theme::apply();
    Theme::Colors dark = Theme::colors();
    QVERIFY(dark.dark);
    QCOMPARE(dark.background.name(), QStringLiteral("#0e1116"));
    QCOMPARE(dark.accent.name(), QStringLiteral("#4c8dff"));
    QCOMPARE(dark.accentText.name(), QStringLiteral("#0b1220"));
    QCOMPARE(dark.muted.name(), QStringLiteral("#93a0b4"));
    QCOMPARE(dark.success.name(), QStringLiteral("#34d399"));
    QCOMPARE(dark.warning.name(), QStringLiteral("#fbbf24"));
    QCOMPARE(dark.danger.name(), QStringLiteral("#f87171"));
    QVERIFY(!Theme::mark(18).isNull());

    qputenv("ORBISCREEN_THEME", "light");
    Theme::apply();
    I18n::instance().setLang(Lang::En);
    Theme::apply();
    QCOMPARE(Theme::font(Theme::FontRole::PageHeader).pixelSize(), 28);
    QCOMPARE(Theme::font(Theme::FontRole::Caption).pixelSize(), 11);
    QCOMPARE(Theme::font(Theme::FontRole::Body).pixelSize(), 14);
    QVERIFY(Theme::font(Theme::FontRole::PageHeader).weight() >= QFont::DemiBold);

    I18n::instance().setLang(Lang::Ar);
    Theme::apply();
    QCOMPARE(Theme::font(Theme::FontRole::PageHeader).pixelSize(), 26);
    I18n::instance().setLang(Lang::En);
    Theme::apply();
}

void UiTests::connectPageStates()
{
    ConnectPage page;
    page.setScreens(QByteArrayLiteral("{\"screens\":[]}"));
    page.setPairings(QByteArrayLiteral("{\"requests\":[],\"clients\":[]}"));
    UiKit::PageHeader *header = page.findChild<UiKit::PageHeader *>();
    QVERIFY(header != nullptr);

    page.update(sampleStatus(true, 0), matrixImage(), QStringLiteral("http://192.168.1.5:8788/client/#token=abc"));
    QCOMPARE(header->title(), QStringLiteral("Ready to Stream"));
    page.update(sampleStatus(true, 1), matrixImage(), QStringLiteral("http://192.168.1.5:8788/client/#token=abc"));
    QCOMPARE(header->title(), QStringLiteral("Streaming Active"));
    page.update(sampleStatus(false, 0), matrixImage(), QStringLiteral("http://192.168.1.5:8788/client/#token=abc"));
    QCOMPARE(header->title(), QStringLiteral("Virtual Display Offline"));
    UiKit::OrbiButton *open = buttonWithText(&page, QStringLiteral("Open"));
    QVERIFY(open != nullptr);
    QVERIFY(!open->isVisibleTo(&page));
}

void UiTests::connectPageScreensAndPairings()
{
    ConnectPage page;
    QSignalSpy closeSpy(&page, &ConnectPage::closeScreenRequested);
    QSignalSpy approveSpy(&page, &ConnectPage::approvePairingRequested);
    QSignalSpy denySpy(&page, &ConnectPage::denyPairingRequested);
    QSignalSpy revokeSpy(&page, &ConnectPage::revokePairingRequested);

    const QByteArray screens = QByteArrayLiteral(
        "{\"screens\":[{\"id\":\"s1\",\"name\":\"Virtual Screen 1\",\"connector\":\"ORBI-1\",\"width\":1920,\"height\":1080}]}");
    page.setScreens(screens);
    UiKit::OrbiButton *close = buttonWithText(&page, QStringLiteral("Close"));
    QVERIFY(close != nullptr);
    close->click();
    QCOMPARE(closeSpy.count(), 1);
    QCOMPARE(closeSpy.takeFirst().at(0).toString(), QStringLiteral("s1"));
    page.setScreens(screens);

    const QByteArray pairings = QByteArrayLiteral(
        "{\"requests\":[{\"request_id\":\"r1\",\"label\":\"Tablet\",\"peer\":\"192.168.1.9\",\"approved\":false},"
        "{\"request_id\":\"r2\",\"label\":\"Phone\",\"approved\":true}],"
        "\"clients\":[{\"client_id\":\"c1\",\"label\":\"Laptop\",\"status\":\"Paired\"}]}");
    page.setPairings(pairings);
    UiKit::OrbiButton *approve = buttonWithText(&page, QStringLiteral("Approve"));
    UiKit::OrbiButton *deny = buttonWithText(&page, QStringLiteral("Deny"));
    UiKit::OrbiButton *revoke = buttonWithText(&page, QStringLiteral("Revoke"));
    QVERIFY(approve && deny && revoke);
    approve->click();
    deny->click();
    revoke->click();
    QCOMPARE(approveSpy.count(), 1);
    QCOMPARE(approveSpy.takeFirst().at(0).toString(), QStringLiteral("r1"));
    QCOMPARE(denySpy.takeFirst().at(0).toString(), QStringLiteral("r1"));
    QCOMPARE(revokeSpy.takeFirst().at(0).toString(), QStringLiteral("c1"));
}

void UiTests::displayPageStates()
{
    DisplayPage page;
    page.setDesktopName(QStringLiteral("KDE Plasma"));
    page.update(sampleStatus(true, 0), true);
    UiKit::PageHeader *header = page.findChild<UiKit::PageHeader *>();
    QVERIFY(header);
    QCOMPARE(header->title(), QStringLiteral("1920 × 1080"));
    QVERIFY(header->subtitleLabel()->text().contains(QStringLiteral("KDE Plasma")));
    QSignalSpy applySpy(&page, &DisplayPage::resolutionApplyRequested);
    UiKit::OrbiButton *apply = buttonWithText(&page, QStringLiteral("Apply"));
    QVERIFY(apply);
    apply->click();
    QCOMPARE(applySpy.count(), 1);
    QCOMPARE(header->title(), QStringLiteral("Applying Changes"));
    QCOMPARE(apply->text(), QStringLiteral("Applying..."));
    QVERIFY(!apply->isEnabled());
    page.resolutionApplied();
    QCOMPARE(header->title(), QStringLiteral("1920 × 1080"));
    QVERIFY(apply->isEnabled());

    UiKit::Switch *toggle = page.findChild<UiKit::Switch *>();
    QVERIFY(toggle);
    QSignalSpy autoSpy(&page, &DisplayPage::autostartChanged);
    toggle->click();
    QCOMPARE(autoSpy.count(), 1);
    QCOMPARE(autoSpy.takeFirst().at(0).toBool(), false);
    page.setAutostart(true);
    QVERIFY(toggle->isChecked());
}

void UiTests::displayProfilesCard()
{
    DisplayPage page;
    QSignalSpy applySpy(&page, &DisplayPage::profileApplyRequested);
    QSignalSpy deleteSpy(&page, &DisplayPage::profileDeleteRequested);
    const QByteArray catalog = QByteArrayLiteral(
        "{\"ok\":true,\"supported\":true,\"topology_fingerprint\":\"abc\","
        "\"profiles\":[{\"id\":\"p1\",\"name\":\"Portable\",\"device_key\":\"key:abcd\","
        "\"device_label\":\"Tablet\",\"mode\":\"extended\",\"width\":1920,\"height\":1080,"
        "\"refresh_hz\":60,\"auto_apply\":true,\"placement\":{\"reference\":{\"name\":\"eDP-1\"},\"offset_x\":1920,\"offset_y\":0}},"
        "{\"id\":\"p2\",\"name\":\"Draw\",\"device_key\":\"key:abcd\",\"device_label\":\"Tablet\","
        "\"mode\":\"mirror\",\"width\":1920,\"height\":1200,\"refresh_hz\":60,\"auto_apply\":false,"
        "\"mirror_source\":{\"name\":\"eDP-1\"}}],"
        "\"physical_outputs\":[{\"name\":\"eDP-1\",\"primary\":true,\"width\":1920,\"height\":1200}],"
        "\"active\":[{\"session_id\":\"s1\",\"device_key\":\"key:abcd\",\"profile_id\":\"p1\","
        "\"profile_name\":\"Portable\",\"profile_mode\":\"extended\"}]}");
    page.setProfiles(catalog);
    UiKit::OrbiButton *apply = buttonWithText(&page, QStringLiteral("Apply"));
    UiKit::OrbiButton *remove = buttonWithText(&page, QStringLiteral("Delete"));
    QVERIFY(apply != nullptr);
    QVERIFY(remove != nullptr);
    int profileApplies = 0;
    for (UiKit::OrbiButton *button : page.findChildren<UiKit::OrbiButton *>()) {
        const QWidget *parentWidget = button->parentWidget();
        const bool inProfileRow = parentWidget
            && parentWidget->objectName() == QStringLiteral("ProfileRow");
        if (inProfileRow && button->text() == QStringLiteral("Apply") && button->isEnabled()) {
            button->click();
            profileApplies++;
        }
    }
    QVERIFY(profileApplies >= 1);
    QCOMPARE(applySpy.count(), 1);
    QCOMPARE(applySpy.takeFirst().at(0).toString(), QStringLiteral("s1"));
    QCOMPARE(deleteSpy.count(), 0);
    remove->click();
    QCOMPARE(deleteSpy.count(), 1);

    page.setProfiles(QByteArrayLiteral("{\"ok\":true,\"supported\":false}"));
    QVERIFY(!buttonWithText(&page, QStringLiteral("Save Current Layout"))->isEnabled());
}

void UiTests::doctorPageStates()
{
    DoctorPage page;
    DaemonStatus status = sampleStatus(true, 0);
    DoctorReport report = sampleReport();
    page.update(status, report, true);
    UiKit::PageHeader *header = page.findChild<UiKit::PageHeader *>();
    QVERIFY(header);
    QCOMPARE(header->title(), QStringLiteral("5 of 6 checks passed"));
    QVERIFY(header->subtitleLabel()->text().contains(QStringLiteral("USB Accessory Bridge")));

    page.update(status, report, false);
    QCOMPARE(header->title(), QStringLiteral("System diagnostics"));

    page.update(status, report, true);
    UiKit::OrbiButton *scan = buttonWithText(&page, QStringLiteral("Scan"));
    UiKit::OrbiButton *fix = buttonWithText(&page, QStringLiteral("Auto-Fix"));
    QVERIFY(scan && fix);
    page.setBusy(true, false);
    QCOMPARE(header->title(), QStringLiteral("Running diagnostics..."));
    QCOMPARE(scan->text(), QStringLiteral("Checking..."));
    QVERIFY(!scan->isEnabled());
    QVERIFY(!fix->isEnabled());
    page.setBusy(false, false);
    QCOMPARE(header->title(), QStringLiteral("5 of 6 checks passed"));
    QVERIFY(scan->isEnabled());
}

void UiTests::navTabsAndWordOwnership()
{
    UiKit::NavTabs nav;
    nav.addTab(QStringLiteral("Connect"), Theme::Glyph::Phone);
    nav.addTab(QStringLiteral("Display & Input"), Theme::Glyph::Monitor);
    nav.addTab(QStringLiteral("Doctor"), Theme::Glyph::Doctor);
    QSignalSpy spy(&nav, &UiKit::NavTabs::currentChanged);
    nav.setCurrentIndex(2);
    QCOMPARE(nav.currentIndex(), 2);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toInt(), 2);
    nav.setLayoutDirection(Qt::RightToLeft);
    QVERIFY(nav.sizeHint().width() > 200);

    UiKit::PageStack stack;
    QWidget first;
    QWidget second;
    stack.addPage(&first);
    stack.addPage(&second);
    stack.setCurrentPage(1, 1);
    QCOMPARE(stack.currentIndex(), 1);
}

void UiTests::animationsSmoke()
{
    Motion::setEnabled(true);
    {
        DisplayPage display;
        display.update(sampleStatus(true, 0), true);
        UiKit::OrbiButton *apply = buttonWithText(&display, QStringLiteral("Apply"));
        QVERIFY(apply);
        apply->click();
        QTest::qWait(240);
        display.resolutionApplied();
        QTest::qWait(220);

        ConnectPage connect;
        connect.update(sampleStatus(true, 2), matrixImage(),
                       QStringLiteral("http://192.168.1.5:8788/client/#token=abc"));
        connect.setScreens(QByteArrayLiteral(
            "{\"screens\":[{\"id\":\"s1\",\"name\":\"Screen\",\"width\":1920,\"height\":1080}]}"));
        connect.setPairings(QByteArrayLiteral(
            "{\"requests\":[{\"request_id\":\"r1\",\"label\":\"Tab\",\"approved\":false}],\"clients\":[]}"));
        QTest::qWait(280);

        DoctorPage doctor;
        doctor.update(sampleStatus(true, 0), sampleReport(), true);
        doctor.setBusy(true, false);
        QTest::qWait(80);
        doctor.setBusy(false, false);
        QTest::qWait(220);

        UiKit::Switch toggle;
        toggle.show();
        toggle.click();
        QTest::qWait(220);

        UiKit::OrbiButton busy(QStringLiteral("Refresh"), Theme::Glyph::Refresh);
        busy.show();
        busy.setBusy(true);
        QTest::qWait(120);
        busy.setBusy(false);

        UiKit::PageStack stack;
        stack.resize(400, 300);
        QWidget first;
        QWidget second;
        stack.addPage(&first);
        stack.addPage(&second);
        stack.show();
        stack.setCurrentPage(1, 1);
        QTest::qWait(260);

        UiKit::ToastHost toast;
        toast.resize(400, 300);
        toast.showMessage(QStringLiteral("Ready"), Theme::Tone::Success);
        QTest::qWait(80);
        toast.showMessage(QStringLiteral("Updated"), Theme::Tone::Accent);
        QTest::qWait(80);

        UiKit::AboutDialog about;
        about.resize(400, 300);
        about.show();
        about.present();
        QTest::qWait(220);
        about.hide();

        MainWindow window;
        window.show();
        QTest::qWait(160);
        window.hide();
    }
    Motion::setEnabled(false);
}

void UiTests::mainWindowBuilds()
{
    MainWindow window;
    QCOMPARE(window.windowTitle(), QStringLiteral("Orbiscreen"));
    QVERIFY(window.findChild<UiKit::NavTabs *>() != nullptr);
    QVERIFY(window.findChild<UiKit::PageStack *>() != nullptr);
    window.show();
    QCoreApplication::processEvents();
    QVERIFY(window.isVisible());
    window.hide();

    UiKit::AboutDialog about;
    about.resize(1040, 780);
    about.show();
    about.present();
    QCoreApplication::processEvents();
    QVERIFY(about.isVisible());
    UiKit::ToastHost toast;
    toast.resize(1040, 780);
    toast.showMessage(QStringLiteral("Ready"), Theme::Tone::Success);
    QVERIFY(toast.isVisible());
}

void UiTests::captureSnapshotsIfRequested()
{
    const QString dirPath = qEnvironmentVariable("ORBISCREEN_GUI_SNAPSHOT_DIR");
    if (dirPath.isEmpty()) return;
    QDir().mkpath(dirPath);

    auto savePage = [&dirPath](QWidget *page, const QString &name) {
        QWidget host;
        host.setObjectName(QStringLiteral("SnapshotHost"));
        host.setStyleSheet(QStringLiteral("QWidget#SnapshotHost { background: %1; }")
                               .arg(Theme::colors().background.name()));
        host.resize(1040, 588);
        page->setParent(&host);
        page->setGeometry(0, 0, 1040, 588);
        page->show();
        QCoreApplication::processEvents();
        page->grab().save(dirPath + QLatin1Char('/') + name + QStringLiteral(".png"));
        page->setParent(nullptr);
        page->hide();
    };

    ConnectPage connect;
    connect.setScreens(QByteArrayLiteral("{\"screens\":[]}"));
    connect.setPairings(QByteArrayLiteral("{\"requests\":[],\"clients\":[]}"));
    connect.update(sampleStatus(true, 0), matrixImage(),
                   QStringLiteral("http://192.168.1.5:8788/client/#token=abc"));
    savePage(&connect, QStringLiteral("connect-ready"));

    connect.update(sampleStatus(true, 2), matrixImage(),
                   QStringLiteral("http://192.168.1.5:8788/client/#token=abc"));
    connect.setScreens(QByteArrayLiteral(
        "{\"screens\":[{\"id\":\"s1\",\"name\":\"Virtual Screen 1\",\"connector\":\"ORBI-1\",\"width\":1920,\"height\":1080},"
        "{\"id\":\"s2\",\"name\":\"Virtual Screen 2\",\"connector\":\"ORBI-2\",\"width\":1920,\"height\":1080}]}"));
    connect.setPairings(QByteArrayLiteral(
        "{\"requests\":[{\"request_id\":\"r1\",\"label\":\"Boox Note Max\",\"peer\":\"192.168.1.9\",\"approved\":false}],"
        "\"clients\":[{\"client_id\":\"c1\",\"label\":\"Pixel 9\",\"status\":\"Paired\"}]}"));
    savePage(&connect, QStringLiteral("connect-active"));

    DisplayPage display;
    display.setDesktopName(QStringLiteral("KDE Plasma"));
    display.update(sampleStatus(true, 0), true);
    display.setProfiles(QByteArrayLiteral(
        "{\"ok\":true,\"supported\":true,\"topology_fingerprint\":\"abc\","
        "\"profiles\":[{\"id\":\"p1\",\"name\":\"Portable\",\"device_key\":\"key:abcd\","
        "\"device_label\":\"Pixel 8\",\"mode\":\"extended\",\"width\":1920,\"height\":1080,"
        "\"refresh_hz\":60,\"auto_apply\":true,\"placement\":{\"reference\":{\"name\":\"eDP-1\"},\"offset_x\":1920,\"offset_y\":0}}],"
        "\"physical_outputs\":[{\"name\":\"eDP-1\",\"primary\":true,\"width\":1920,\"height\":1200}],"
        "\"active\":[{\"session_id\":\"s1\",\"device_key\":\"key:abcd\",\"profile_id\":\"p1\","
        "\"profile_name\":\"Portable\",\"profile_mode\":\"extended\"}]}"));
    savePage(&display, QStringLiteral("display-ready"));

    DoctorPage doctor;
    doctor.update(sampleStatus(true, 0), sampleReport(), true);
    savePage(&doctor, QStringLiteral("doctor-results"));

    MainWindow window;
    window.show();
    QCoreApplication::processEvents();
    window.grab().save(dirPath + QStringLiteral("/shell.png"));

    QByteArray manyClients = QByteArrayLiteral("{\"requests\":[],\"clients\":[");
    for (int i = 0; i < 7; ++i) {
        if (i > 0) manyClients += ',';
        manyClients += QByteArrayLiteral("{\"client_id\":\"c") + QByteArray::number(i)
            + QByteArrayLiteral("\",\"label\":\"Device ") + QByteArray::number(i)
            + QByteArrayLiteral("\",\"status\":\"approved\"}");
    }
    manyClients += QByteArrayLiteral("]}");
    connect.setPairings(manyClients);
    connect.retranslate();
    savePage(&connect, QStringLiteral("connect-many-en"));
    I18n::instance().setLang(Lang::Ar);
    QApplication::setLayoutDirection(Qt::RightToLeft);
    Theme::apply();
    connect.retranslate();
    savePage(&connect, QStringLiteral("connect-many-ar"));
    I18n::instance().setLang(Lang::En);
    QApplication::setLayoutDirection(Qt::LeftToRight);
    Theme::apply();
    connect.retranslate();
    qputenv("ORBISCREEN_THEME", "dark");
    Theme::apply();
    QCoreApplication::processEvents();
    window.update();
    window.grab().save(dirPath + QStringLiteral("/shell-dark.png"));
    const QList<QAction *> actions = window.findChildren<QAction *>();
    for (QAction *action : actions) {
        if (action->text() == QStringLiteral("العربية")) {
            action->trigger();
            break;
        }
    }
    QCoreApplication::processEvents();
    QTest::qWait(60);
    window.update();
    window.grab().save(dirPath + QStringLiteral("/shell-dark-ar.png"));
    qputenv("ORBISCREEN_THEME", "light");
    I18n::instance().setLang(Lang::En);
    Theme::apply();
    window.hide();
}

QTEST_MAIN(UiTests)
#include "tst_ui.moc"
