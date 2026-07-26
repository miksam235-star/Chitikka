#pragma once

#include <QMainWindow>
#include <QString>

namespace Ui { class SelfieWindow; }
class QFrame;

class SelfieWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit SelfieWindow(QWidget* parent = nullptr);
    ~SelfieWindow();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void onChoosePhoto();
    void onContinue();

private:
    Ui::SelfieWindow* ui;

    QString selectedImagePath_;
    QString selectedHairSituation_ = "Full Hair";
    QString selectedHairType_ = "Wavy";
    QString selectedHairDensity_ = "Medium";

    // Applies the "selected card" style to `card`, resets `siblingA`/`siblingB`
    // (pass nullptr if there's only one other option), and records `value`.
    void selectCard(QFrame* card, QFrame* siblingA, QFrame* siblingB,
                     QString& target, const QString& value);
};
