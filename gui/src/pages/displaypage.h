// Orbiscreen - Qt Display page (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QByteArray>
#include <QList>
#include <QSize>
#include <QWidget>

#include "report.h"
#include "uikit.h"

class QLabel;
class QShowEvent;
class QVBoxLayout;

class DisplayPage : public QWidget {
    Q_OBJECT

public:
    explicit DisplayPage(QWidget *parent = nullptr);

    void update(const DaemonStatus &status, bool autostart);
    void setAutostart(bool enabled);
    void resolutionApplied();
    void setProfiles(const QByteArray &payload);
    void retranslate();
    void setDesktopName(const QString &desktop);

signals:
    void resolutionApplyRequested(int width, int height, int fps);
    void autostartChanged(bool enabled);
    void profileApplyRequested(const QString &sessionId, const QString &profileId);
    void profileSaveRequested(const QString &sessionId, const QString &name, bool autoApply);
    void profileCreateRequested(const QString &json);
    void profileUpdateRequested(const QString &json);
    void profileDeleteRequested(const QString &profileId);
    void profilesRefreshRequested();

protected:
    void showEvent(QShowEvent *event) override;

private:
    void applySelection();
    void updateApplyState();
    void refreshHeader();
    void setApplying(bool applying);
    void renderProfiles();
    void openNewProfileDialog();
    void openSaveProfileDialog();
    void openRenameProfileDialog(const QString &profileJson);
    struct ProfileRow {
        QWidget *row = nullptr;
        QLabel *title = nullptr;
        QLabel *detail = nullptr;
        QLabel *state = nullptr;
    };
    QList<ProfileRow> m_profileRows;

    UiKit::PageHeader *m_header = nullptr;
    UiKit::PageHeader::Metric m_fpsMetric;
    UiKit::PageHeader::Metric m_encoderMetric;

    UiKit::Card *m_geometryCard = nullptr;
    UiKit::Card *m_encoderCard = nullptr;
    UiKit::Card *m_inputCard = nullptr;
    UiKit::Card *m_systemCard = nullptr;
    UiKit::Card *m_profilesCard = nullptr;

    QWidget *m_fields = nullptr;
    QLabel *m_resolutionCaption = nullptr;
    QLabel *m_fpsCaption = nullptr;
    QLabel *m_encoder = nullptr;
    QLabel *m_touchTitle = nullptr;
    QLabel *m_touchDesc = nullptr;
    QLabel *m_stylusTitle = nullptr;
    QLabel *m_stylusDesc = nullptr;
    QLabel *m_autostartTitle = nullptr;
    QLabel *m_autostartDesc = nullptr;
    UiKit::Select *m_resolution = nullptr;
    UiKit::Select *m_fps = nullptr;
    UiKit::OrbiButton *m_apply = nullptr;
    UiKit::IndeterminateProgress *m_progress = nullptr;
    UiKit::Switch *m_autostart = nullptr;
    UiKit::OrbiButton *m_newProfile = nullptr;
    UiKit::OrbiButton *m_saveLayout = nullptr;
    QWidget *m_profilesBody = nullptr;
    QLabel *m_profilesNotice = nullptr;
    QVBoxLayout *m_profilesList = nullptr;
    QByteArray m_profilesJson;
    bool m_profilesSupported = false;
    QString m_activeSessionId;
    QString m_desktopName;
    QString m_encoderText;
    QSize m_appliedResolution;
    int m_appliedFps = 0;
    bool m_updating = false;
    bool m_pendingResolution = false;
    bool m_pendingAutostart = false;
    bool m_applying = false;
};
