#include "selfiewindow.h"
#include "ui_selfiewindow.h"
#include "resultswindow.h"
#include "faceanalyzer.h"

#include <opencv2/opencv.hpp>

#include <QCoreApplication>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPixmap>

SelfieWindow::SelfieWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::SelfieWindow)
{
    ui->setupUi(this);

    connect(ui->uploadButton, &QPushButton::clicked, this, &SelfieWindow::onChoosePhoto);
    connect(ui->pushButton, &QPushButton::clicked, this, &SelfieWindow::onContinue);

    // Make the attribute cards clickable, radio-button style.
    ui->frame_2->installEventFilter(this);   // Full Hair
    ui->frame_3->installEventFilter(this);   // Bald
    ui->frame_4->installEventFilter(this);   // Straight
    ui->frame_5->installEventFilter(this);   // Wavy
    ui->frame_6->installEventFilter(this);   // Curly
    ui->frame_7->installEventFilter(this);   // Thin
    ui->frame_8->installEventFilter(this);   // Medium
    ui->frame_9->installEventFilter(this);   // Thick
}

SelfieWindow::~SelfieWindow()
{
    delete ui;
}

bool SelfieWindow::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::MouseButtonPress)
    {
        if (watched == ui->frame_2)
            selectCard(ui->frame_2, ui->frame_3, nullptr, selectedHairSituation_, "Full Hair");
        else if (watched == ui->frame_3)
            selectCard(ui->frame_3, ui->frame_2, nullptr, selectedHairSituation_, "Bald");
        else if (watched == ui->frame_4)
            selectCard(ui->frame_4, ui->frame_5, ui->frame_6, selectedHairType_, "Straight");
        else if (watched == ui->frame_5)
            selectCard(ui->frame_5, ui->frame_4, ui->frame_6, selectedHairType_, "Wavy");
        else if (watched == ui->frame_6)
            selectCard(ui->frame_6, ui->frame_4, ui->frame_5, selectedHairType_, "Curly");
        else if (watched == ui->frame_7)
            selectCard(ui->frame_7, ui->frame_8, ui->frame_9, selectedHairDensity_, "Thin");
        else if (watched == ui->frame_8)
            selectCard(ui->frame_8, ui->frame_7, ui->frame_9, selectedHairDensity_, "Medium");
        else if (watched == ui->frame_9)
            selectCard(ui->frame_9, ui->frame_7, ui->frame_8, selectedHairDensity_, "Thick");
    }

    return QMainWindow::eventFilter(watched, event);
}

void SelfieWindow::selectCard(QFrame* card, QFrame* siblingA, QFrame* siblingB,
                               QString& target, const QString& value)
{
    static const QString selectedStyle =
        "QFrame { background-color: #23344D; border: 2px solid #5B9DFF; border-radius: 15px; }";
    static const QString unselectedStyle =
        "QFrame { background-color: #1A1F28; border: 1px solid #2E3440; border-radius: 15px; }";

    card->setStyleSheet(selectedStyle);
    if (siblingA) siblingA->setStyleSheet(unselectedStyle);
    if (siblingB) siblingB->setStyleSheet(unselectedStyle);

    target = value;
}

void SelfieWindow::onChoosePhoto()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Choose a selfie", QString(), "Images (*.png *.jpg *.jpeg)");

    if (path.isEmpty())
        return;

    selectedImagePath_ = path;

    QPixmap pixmap(path);
    ui->selfiePreview->setPixmap(
        pixmap.scaled(ui->selfiePreview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->selfiePreview->setText("");
}

void SelfieWindow::onContinue()
{
    if (selectedImagePath_.isEmpty())
    {
        QMessageBox::warning(this, "No photo", "Please choose a selfie first.");
        return;
    }

    cv::Mat image = cv::imread(selectedImagePath_.toStdString());
    if (image.empty())
    {
        QMessageBox::warning(this, "Error", "Could not load the selected image.");
        return;
    }

    static FaceAnalyzer analyzer(
        QDir(QCoreApplication::applicationDirPath())
            .filePath("models/shape_predictor_68_face_landmarks.dat")
            .toStdString());

    try
    {
        FaceMeasurements measurements = analyzer.analyze(image);

        auto* results = new ResultsWindow(); // parent-less: owns itself, closes independently
        results->setAttribute(Qt::WA_DeleteOnClose);
        results->setResults(
            QString::fromStdString(measurements.faceShape),
            selectedHairType_,
            selectedHairDensity_,
            selectedHairSituation_);
        results->show();

        close();
    }
    catch (const std::exception& e)
    {
        QMessageBox::warning(this, "Could not analyze photo", e.what());
    }
}
