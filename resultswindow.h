#pragma once

#include <QMainWindow>
#include <QString>

namespace Ui { class ResultsWindow; }

class ResultsWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ResultsWindow(QWidget* parent = nullptr);
    ~ResultsWindow();

    // Populates every label on the results screen with real data instead
    // of the hardcoded "OVAL" placeholder that shipped in CHITTIKA.ui.
    void setResults(const QString& faceShape,
                     const QString& hairType,
                     const QString& hairDensity,
                     const QString& hairSituation);

private:
    Ui::ResultsWindow* ui;
};
