// Orbiscreen - Qt Display page (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QSize>
#include <QWidget>

#include "report.h"
#include "uikit.h"

class QLabel;

class DisplayPage : public QWidget {
    Q_OBJECT

public:
    explicit DisplayPage(QWidget *parent = nullptr);

    void update(const DaemonStatus &status, bool autostart);
    void setAutostart(bool enabled);
    void resolutionApplied();
    void retranslate();
    void setDesktopName(const QString &desktop);

signals:
    void resolutionApplyRequested(int width, int height, int fps);
    void autostartChanged(bool enabled);

private:
    void applySelection();
    void updateApplyState();
    void refreshHeader();
    void setApplying(bool applying);

    UiKit::PageHeader *m_header = nullptr;
    UiKit::PageHeader::Metric m_fpsMetric;
    UiKit::PageHeader::Metric m_encoderMetric;

    UiKit::Card *m_geometryCard = nullptr;
    UiKit::Card *m_encoderCard = nullptr;
    UiKit::Card *m_inputCard = nullptr;
    UiKit::Card *m_systemCard = nullptr;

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
    QString m_desktopName;
    QString m_encoderText;
    QSize m_appliedResolution;
    int m_appliedFps = 0;
    bool m_updating = false;
    bool m_pendingResolution = false;
    bool m_pendingAutostart = false;
    bool m_applying = false;
};
