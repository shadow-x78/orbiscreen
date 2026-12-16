// Orbiscreen - Qt Doctor page (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QWidget>

#include "report.h"
#include "uikit.h"

class QLabel;

class DoctorPage : public QWidget {
    Q_OBJECT

public:
    explicit DoctorPage(QWidget *parent = nullptr);

    void update(const DaemonStatus &status, const DoctorReport &report, bool hasReport);
    void setBusy(bool scanning, bool fixing);
    void retranslate();

signals:
    void scanRequested();
    void fixRequested();

private:
    void applyReport();
    void refreshHeader();
    void setRow(int index, const QString &kind, const QString &value);
    QString notesText() const;

    UiKit::PageHeader *m_header = nullptr;
    UiKit::PageHeader::Metric m_passedMetric;
    UiKit::PageHeader::Metric m_warningsMetric;

    UiKit::Card *m_resultsCard = nullptr;
    UiKit::Card *m_notesCard = nullptr;
    UiKit::IndeterminateProgress *m_progress = nullptr;
    QWidget *m_emptyPanel = nullptr;
    QLabel *m_empty = nullptr;
    QWidget *m_rowsHost = nullptr;
    QLabel *m_notesText = nullptr;
    QLabel *m_rowTitles[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
    UiKit::IconTile *m_rowIcons[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
    QLabel *m_rowValues[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
    QList<QWidget *> m_rows;
    QList<QWidget *> m_dividers;
    UiKit::OrbiButton *m_scan = nullptr;
    UiKit::OrbiButton *m_fix = nullptr;

    DaemonStatus m_status;
    DoctorReport m_report;
    bool m_hasReport = false;
    bool m_scanning = false;
    bool m_fixing = false;
    QString m_rowKinds[6];
    QString m_rowValueText[6];
};
