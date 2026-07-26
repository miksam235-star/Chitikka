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
    };

    // These reference ratios came from averaging face_dataset.csv per shape
    // in the original classifier code. If you re-measure the dataset (e.g.
    // after changing how chinLength is computed), regenerate these numbers
    // to match, or classification accuracy will drift.
    const FaceProfile kProfiles[] = {
        {"Oval",    0.9514851932, 0.9129707853, 0.9187451940, 0.4361233670},
        {"Round",   0.8627088757, 0.8512697796, 0.9033516185, 0.4162427411},
        {"Square",  0.9811313986, 0.9346020580, 0.9465599314, 0.4451038247},
        {"Diamond", 0.9307141197, 0.9378510940, 0.9057547969, 0.4282832683},
        {"Oblong",  0.8579542426, 0.8413505422, 0.7900774002, 0.3797573491}
    };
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
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return std::sqrt(dx * dx + dy * dy);
}

double FaceAnalyzer::jawAngleBetween(const cv::Point& left, const cv::Point& chin, const cv::Point& right)
{
    double v1x = left.x - chin.x, v1y = left.y - chin.y;
    double v2x = right.x - chin.x, v2y = right.y - chin.y;

    double dot = (v1x * v2x) + (v1y * v2y);
    double m1 = std::sqrt(v1x * v1x + v1y * v1y);
    double m2 = std::sqrt(v2x * v2x + v2y * v2y);

    if (m1 == 0 || m2 == 0)
        return 0.0;

    double cosAngle = dot / (m1 * m2);
    cosAngle = std::max(-1.0, std::min(1.0, cosAngle));

    return std::acos(cosAngle) * (180.0 / CV_PI);
}

std::string FaceAnalyzer::classify(FaceMeasurements& m)
{
    auto score = [&](const FaceProfile& p) {
        return std::abs(m.faceRatio - p.faceRatio)
             + std::abs(m.foreheadRatio - p.foreheadRatio)
             + std::abs(m.jawRatio - p.jawRatio)
             + std::abs(m.chinRatio - p.chinRatio);
    };

    std::string best = kProfiles[0].name;
    double bestScore = score(kProfiles[0]);

    for (const auto& profile : kProfiles)
    {
        double s = score(profile);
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
    dlib::cv_image<dlib::bgr_pixel> dlibImage(image);

    std::vector<dlib::rectangle> faces = detector_(dlibImage);

    if (faces.empty())
        throw std::runtime_error("No face detected. Try a clearer, front-facing, well-lit photo.");

    dlib::full_object_detection shape = predictor_(dlibImage, faces[0]);

    std::vector<cv::Point> pts;
    pts.reserve(68);
    for (int i = 0; i < 68; ++i)
        pts.emplace_back(shape.part(i).x(), shape.part(i).y());

    FaceMeasurements m;
    m.faceLength    = distance(pts[27], pts[8]);
    m.foreheadWidth = distance(pts[17], pts[26]);
    m.faceWidth     = distance(pts[2], pts[14]);
    m.jawWidth      = distance(pts[4], pts[12]);
    m.chinLength    = distance(pts[8], pts[57]);
    m.jawAngle      = jawAngleBetween(pts[6], pts[8], pts[10]);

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
    // TODO: replace these with your own curated recommendations.
    // Only "Oval" reflects what was actually shown in CHITTIKA.ui;
    // the rest are reasonable placeholders so every shape returns something.
    static const std::map<std::string, std::vector<std::string>> table = {
        {"Oval",    {"Textured Crop", "Low Taper Fade", "Messy Quiff"}},
        {"Round",   {"Pompadour", "Side Part", "Long Layers on Top"}},
        {"Square",  {"Crew Cut", "Undercut", "Textured Fringe"}},
        {"Diamond", {"Side-Swept Fringe", "Layered Style", "Soft Curtain Fringe"}},
        {"Oblong",  {"Fringe / Bangs", "Medium Length Waves", "Caesar Cut"}}
    };

    auto it = table.find(faceShape);
    if (it != table.end())
        return it->second;

    return {"Classic Crop", "Side Part", "Textured Fringe"};
}
