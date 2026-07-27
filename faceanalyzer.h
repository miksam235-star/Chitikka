#pragma once

#include <opencv2/opencv.hpp>
#include <dlib/image_processing/frontal_face_detector.h>
#include <dlib/image_processing.h>
#include <string>
#include <vector>

// Holds all the measurements + the final classified shape for one face.
struct FaceMeasurements
{
    double faceLength     = 0;
    double foreheadWidth  = 0;
    double faceWidth      = 0;
    double jawWidth       = 0;
    double chinLength     = 0;
    double jawAngle       = 0;

    double faceRatio      = 0;
    double foreheadRatio  = 0;
    double jawRatio       = 0;
    double chinRatio      = 0;

    std::string faceShape; // "Oval", "Round", "Square", "Diamond", "Oblong"
};

// Wraps dlib's 68-point landmark detector + the ratio-based classifier
// that was originally in "chitika code 68 points calc.cpp", so it can be
// called from the Qt app instead of only running as a standalone console tool.
class FaceAnalyzer
{
public:
    // predictorPath: path to shape_predictor_68_face_landmarks.dat
    // Throws std::runtime_error if the model file can't be loaded.
    explicit FaceAnalyzer(const std::string& predictorPath);

    // Runs detection + landmarking + classification on a single image.
    // Throws std::runtime_error if no face is found.
    FaceMeasurements analyze(const cv::Mat& image) const;

    // Returns 3 recommended hairstyles for a given face shape.
    // NOTE: these are placeholder suggestions - replace with your own
    // curated list per shape (and optionally per hair type/density too).
    static std::vector<std::string> recommendHairstyles(const std::string& faceShape);

private:
    mutable dlib::frontal_face_detector detector_;
    dlib::shape_predictor predictor_;

    static double distance(const cv::Point& p1, const cv::Point& p2);
    static double jawAngleBetween(const cv::Point& left, const cv::Point& chin, const cv::Point& right);
    static std::string classify(FaceMeasurements& m);
};
