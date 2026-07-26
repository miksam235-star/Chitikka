#include "resultswindow.h"
#include "ui_resultswindow.h"
#include "faceanalyzer.h"

namespace
{
    QString describeShape(const QString& shape)
    {
        if (shape == "Oval")    return "Your face shape has balanced proportions.";
        if (shape == "Round")   return "Your face shape is soft, with similar width and length.";
        if (shape == "Square")  return "Your face shape has a strong, angular jawline.";
        if (shape == "Diamond") return "Your face shape is widest at the cheekbones.";
        if (shape == "Oblong")  return "Your face shape is longer than it is wide.";
        return "";
    }
}

ResultsWindow::ResultsWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::ResultsWindow)
{
    ui->setupUi(this);

    connect(ui->pushButton_2, &QPushButton::clicked, this, &ResultsWindow::close);
    // ui->pushButton (SAVE RESULTS) is left unconnected for now -
    // wire it up to whatever export/save behavior you want.
}

ResultsWindow::~ResultsWindow()
{
    delete ui;
}

void ResultsWindow::setResults(const QString& faceShape,
                                const QString& hairType,
                                const QString& hairDensity,
                                const QString& hairSituation)
{
    ui->label_4->setText(faceShape.toUpper());
    ui->label_6->setText(" " + describeShape(faceShape));

    ui->label_12->setText(hairType.toUpper());
    ui->label_13->setText(hairDensity.toUpper());
    ui->label_14->setText("NORMAL"); // no hairline question in selfiewindow.ui yet - see README
    ui->label_15->setText(hairSituation.toUpper());

    const auto recs = FaceAnalyzer::recommendHairstyles(faceShape.toStdString());
    if (recs.size() > 0) ui->label_19->setText(QString::fromStdString(recs[0]));
    if (recs.size() > 1) ui->label_20->setText(QString::fromStdString(recs[1]));
    if (recs.size() > 2) ui->label_21->setText(QString::fromStdString(recs[2]));
}
