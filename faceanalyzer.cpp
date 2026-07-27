#include "faceanalyzer.h"

#include <dlib/opencv.h>
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>

namespace
{
struct FaceProfile
{
    std::string name;
    double faceRatio;
    double foreheadRatio;
    double jawRatio;
    double chinRatio;
    double chinAngle;
};

// faceRatio, jawRatio, chinAngle: averaged from face_dataset.csv (DataCollection.cpp).
// foreheadRatio, chinRatio: from the 68-point reference classifier (complementary features).
const FaceProfile kProfiles[] = {
    {"Oval",    0.8668182600, 0.9129707853, 0.8487554400, 0.4361233670, 120.6265200000},
    {"Round",   0.8480124800, 0.8512697796, 0.8632136200, 0.4162427411, 124.8055400000},
    {"Square",  0.8779162000, 0.9346020580, 0.8733176400, 0.4451038247, 124.0894800000},
    {"Diamond", 0.8709711667, 0.9378510940, 0.8648100417, 0.4282832683, 118.6036041667},
    {"Oblong",  0.9200000000, 0.8413505422, 0.7900774002, 0.3797573491, 117.0000000000}
};

constexpr double kChinAngleWeight = 0.01;
}

FaceAnalyzer::FaceAnalyzer(const std::string& predictorPath)
    : detector_(dlib::get_frontal_face_detector())
{
    try
    {
        dlib::deserialize(predictorPath) >> predictor_;
    }
    catch (const std::exception&)
    {
        throw std::runtime_error(
            "Could not load the landmark model at: " + predictorPath +
            "\nMake sure shape_predictor_68_face_landmarks.dat is in the models/ folder.");
    }
}

double FaceAnalyzer::distance(const cv::Point& p1, const cv::Point& p2)
{
    const double dx = p2.x - p1.x;
    const double dy = p2.y - p1.y;
    return std::sqrt(dx * dx + dy * dy);
}

double FaceAnalyzer::jawAngleBetween(const cv::Point& left, const cv::Point& chin, const cv::Point& right)
{
    const double v1x = left.x - chin.x;
    const double v1y = left.y - chin.y;
    const double v2x = right.x - chin.x;
    const double v2y = right.y - chin.y;

    const double dot = (v1x * v2x) + (v1y * v2y);
    const double m1 = std::sqrt(v1x * v1x + v1y * v1y);
    const double m2 = std::sqrt(v2x * v2x + v2y * v2y);

    if (m1 == 0 || m2 == 0)
        return 0.0;

    double cosAngle = dot / (m1 * m2);
    cosAngle = std::max(-1.0, std::min(1.0, cosAngle));

    return std::acos(cosAngle) * (180.0 / CV_PI);
}

std::string FaceAnalyzer::classify(FaceMeasurements& m)
{
    // Long, narrow faces: oblong heuristic (not in training CSV).
    if (m.faceRatio >= 0.92 && m.jawRatio <= 0.85)
    {
        m.faceShape = "Oblong";
        return m.faceShape;
    }

    auto score = [&](const FaceProfile& p) {
        return std::abs(m.faceRatio - p.faceRatio)
             + std::abs(m.foreheadRatio - p.foreheadRatio)
             + std::abs(m.jawRatio - p.jawRatio)
             + std::abs(m.chinRatio - p.chinRatio)
             + (std::abs(m.jawAngle - p.chinAngle) * kChinAngleWeight);
    };

    std::string best = kProfiles[0].name;
    double bestScore = score(kProfiles[0]);

    for (const auto& profile : kProfiles)
    {
        const double s = score(profile);
        if (s < bestScore)
        {
            bestScore = s;
            best = profile.name;
        }
    }

    m.faceShape = best;
    return best;
}

FaceMeasurements FaceAnalyzer::analyze(const cv::Mat& image) const
{
    cv::Mat working = image;
    if (working.cols < 640)
    {
        const double scale = 640.0 / working.cols;
        cv::resize(working, working, cv::Size(), scale, scale, cv::INTER_LINEAR);
    }

    dlib::cv_image<dlib::bgr_pixel> dlibImage(working);

    std::vector<dlib::rectangle> faces = detector_(dlibImage);

    if (faces.empty())
        throw std::runtime_error("No face detected. Try a clearer, front-facing, well-lit photo.");

    const auto largestFace = std::max_element(
        faces.begin(),
        faces.end(),
        [](const dlib::rectangle& a, const dlib::rectangle& b) {
            return a.area() < b.area();
        });

    dlib::full_object_detection shape = predictor_(dlibImage, *largestFace);

    std::vector<cv::Point> pts;
    pts.reserve(68);
    for (int i = 0; i < 68; ++i)
        pts.emplace_back(shape.part(i).x(), shape.part(i).y());

    FaceMeasurements m;
    // Same landmark pairs as DataCollection.cpp / face_dataset.csv.
    m.faceLength    = distance(pts[27], pts[8]);
    m.foreheadWidth = distance(pts[17], pts[26]);
    m.faceWidth     = distance(pts[2], pts[14]);   // cheekbone width in dataset
    m.jawWidth      = distance(pts[4], pts[12]);
    m.chinLength    = distance(pts[8], pts[57]);
    m.jawAngle      = jawAngleBetween(pts[5], pts[8], pts[11]);

    if (m.faceWidth > 0)
    {
        m.faceRatio     = m.faceLength / m.faceWidth;
        m.foreheadRatio = m.foreheadWidth / m.faceWidth;
        m.jawRatio      = m.jawWidth / m.faceWidth;
        m.chinRatio     = m.chinLength / m.faceWidth;
    }

    classify(m);
    return m;
}

std::vector<std::string> FaceAnalyzer::recommendHairstyles(const std::string& faceShape)
{
    static const std::map<std::string, std::vector<std::string>> table = {
        {"Oval",    {"Textured Crop", "Low Taper Fade", "Messy Quiff"}},
        {"Round",   {"Pompadour", "Side Part", "Long Layers on Top"}},
        {"Square",  {"Crew Cut", "Undercut", "Textured Fringe"}},
        {"Diamond", {"Side-Swept Fringe", "Layered Style", "Soft Curtain Fringe"}},
        {"Oblong",  {"Fringe / Bangs", "Medium Length Waves", "Caesar Cut"}}
    };

    const auto it = table.find(faceShape);
    if (it != table.end())
        return it->second;

    return {"Classic Crop", "Side Part", "Textured Fringe"};
}
