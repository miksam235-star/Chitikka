#include <opencv2/opencv.hpp>

#include <dlib/opencv.h>
#include <dlib/image_processing.h>
#include <dlib/image_processing/frontal_face_detector.h>

#include <iostream>
#include <vector>
#include <cmath>
#include <string>

struct FaceMeasurements
{
    double faceLength;
    double foreheadWidth;
    double faceWidth;
    double jawWidth;
    double chinLength;
    double jawAngle;

    double faceRatio;
    double foreheadRatio;
    double jawRatio;
    double chinRatio;

    std::string faceShape;
};

struct FaceProfile
{
    std::string name;

    double faceRatio;
    double foreheadRatio;
    double jawRatio;
    double chinRatio;
};

double calculateDistance(
    const cv::Point& p1,
    const cv::Point& p2)
{
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;

    return std::sqrt(
        dx * dx + dy * dy
    );
}

double calculateJawAngle(
    const cv::Point& leftJaw,
    const cv::Point& chin,
    const cv::Point& rightJaw)
{
    double v1x = leftJaw.x - chin.x;
    double v1y = leftJaw.y - chin.y;

    double v2x = rightJaw.x - chin.x;
    double v2y = rightJaw.y - chin.y;

    double dotProduct =
        (v1x * v2x) +
        (v1y * v2y);

    double magnitude1 =
        std::sqrt(
            v1x * v1x +
            v1y * v1y
        );

    double magnitude2 =
        std::sqrt(
            v2x * v2x +
            v2y * v2y
        );

    if (magnitude1 == 0 ||
        magnitude2 == 0)
    {
        return 0.0;
    }

    double cosAngle =
        dotProduct /
        (magnitude1 * magnitude2);

    if (cosAngle > 1.0)
        cosAngle = 1.0;

    if (cosAngle < -1.0)
        cosAngle = -1.0;

    double angle =
        std::acos(cosAngle);

    return angle * (180.0 / CV_PI);
}

FaceMeasurements measureFace(
    const std::vector<cv::Point>& points)
{
    FaceMeasurements measurements;

    measurements.faceLength =
        calculateDistance(
            points[27],
            points[8]
        );

    measurements.foreheadWidth =
        calculateDistance(
            points[17],
            points[26]
        );

    measurements.faceWidth =
        calculateDistance(
            points[2],
            points[14]
        );

    measurements.jawWidth =
        calculateDistance(
            points[4],
            points[12]
        );

    measurements.chinLength =
        calculateDistance(
            points[8],
            points[57]
        );

    measurements.jawAngle =
        calculateJawAngle(
            points[6],
            points[8],
            points[10]
        );

    if (measurements.faceWidth > 0)
    {
        measurements.faceRatio =
            measurements.faceLength /
            measurements.faceWidth;

        measurements.foreheadRatio =
            measurements.foreheadWidth /
            measurements.faceWidth;

        measurements.jawRatio =
            measurements.jawWidth /
            measurements.faceWidth;

        measurements.chinRatio =
            measurements.chinLength /
            measurements.faceWidth;
    }
    else
    {
        measurements.faceRatio = 0;
        measurements.foreheadRatio = 0;
        measurements.jawRatio = 0;
        measurements.chinRatio = 0;
    }

    return measurements;
}

double calculateProfileScore(
    const FaceMeasurements& measurements,
    const FaceProfile& profile)
{
    double score = 0.0;

    score += std::abs(
        measurements.faceRatio -
        profile.faceRatio
    );

    score += std::abs(
        measurements.foreheadRatio -
        profile.foreheadRatio
    );

    score += std::abs(
        measurements.jawRatio -
        profile.jawRatio
    );

    score += std::abs(
        measurements.chinRatio -
        profile.chinRatio
    );

    return score;
}

std::string classifyFaceShape(
    FaceMeasurements& measurements)
{
    FaceProfile profiles[] =
    {
        {
            "Oval",
            0.9514851932,
            0.9129707853,
            0.9187451940,
            0.4361233670
        },

        {
            "Round",
            0.8627088757,
            0.8512697796,
            0.9033516185,
            0.4162427411
        },

        {
            "Square",
            0.9811313986,
            0.9346020580,
            0.9465599314,
            0.4451038247
        },

        {
            "Diamond",
            0.9307141197,
            0.9378510940,
            0.9057547969,
            0.4282832683
        },

        {
            "Oblong",
            0.8579542426,
            0.8413505422,
            0.7900774002,
            0.3797573491
        }
    };

    int profileCount =
        sizeof(profiles) /
        sizeof(profiles[0]);

    double lowestScore =
        calculateProfileScore(
            measurements,
            profiles[0]
        );

    std::string bestShape =
        profiles[0].name;

    for (int i = 1;
         i < profileCount;
         i++)
    {
        double score =
            calculateProfileScore(
                measurements,
                profiles[i]
            );

        if (score < lowestScore)
        {
            lowestScore = score;
            bestShape =
                profiles[i].name;
        }
    }

    measurements.faceShape =
        bestShape;

    return bestShape;
}

void drawLandmarks(
    cv::Mat& image,
    const std::vector<cv::Point>& points)
{
    for (int i = 0;
         i < points.size();
         i++)
    {
        cv::circle(
            image,
            points[i],
            2,
            cv::Scalar(
                0,
                255,
                0
            ),
            cv::FILLED
        );

        cv::putText(
            image,
            std::to_string(i),
            points[i] +
            cv::Point(3, -3),
            cv::FONT_HERSHEY_SIMPLEX,
            0.35,
            cv::Scalar(
                255,
                255,
                255
            ),
            1
        );
    }
}

void drawMeasurementLines(
    cv::Mat& image,
    const std::vector<cv::Point>& points)
{
    cv::line(
        image,
        points[27],
        points[8],
        cv::Scalar(
            255,
            0,
            0
        ),
        2
    );

    cv::line(
        image,
        points[17],
        points[26],
        cv::Scalar(
            0,
            255,
            255
        ),
        2
    );

    cv::line(
        image,
        points[2],
        points[14],
        cv::Scalar(
            0,
            165,
            255
        ),
        2
    );

    cv::line(
        image,
        points[4],
        points[12],
        cv::Scalar(
            255,
            0,
            255
        ),
        2
    );

    cv::line(
        image,
        points[8],
        points[57],
        cv::Scalar(
            0,
            255,
            0
        ),
        2
    );
}

void showResults(
    const FaceMeasurements& measurements)
{
    std::cout
        << "\n-----------------------------\n";

    std::cout
        << "Face Shape: "
        << measurements.faceShape
        << std::endl;

    std::cout
        << "Face Length: "
        << measurements.faceLength
        << " pixels"
        << std::endl;

    std::cout
        << "Estimated Forehead Width: "
        << measurements.foreheadWidth
        << " pixels"
        << std::endl;

    std::cout
        << "Estimated Face Width: "
        << measurements.faceWidth
        << " pixels"
        << std::endl;

    std::cout
        << "Jaw Width: "
        << measurements.jawWidth
        << " pixels"
        << std::endl;

    std::cout
        << "Chin Length: "
        << measurements.chinLength
        << " pixels"
        << std::endl;

    std::cout
        << "Jaw Angle: "
        << measurements.jawAngle
        << " degrees"
        << std::endl;

    std::cout
        << "Face Ratio: "
        << measurements.faceRatio
        << std::endl;

    std::cout
        << "Forehead Ratio: "
        << measurements.foreheadRatio
        << std::endl;

    std::cout
        << "Jaw Ratio: "
        << measurements.jawRatio
        << std::endl;

    std::cout
        << "Chin Ratio: "
        << measurements.chinRatio
        << std::endl;

    std::cout
        << "-----------------------------\n";
}

int main(
    int argc,
    char** argv)
{
    if (argc < 2)
    {
        std::cout
            << "Usage: face_shape_detector <image_path>"
            << std::endl;

        return -1;
    }

    cv::Mat image =
        cv::imread(
            argv[1]
        );

    if (image.empty())
    {
        std::cout
            << "Could not load image."
            << std::endl;

        return -1;
    }

    dlib::frontal_face_detector detector =
        dlib::get_frontal_face_detector();

    dlib::shape_predictor predictor;

    try
    {
        dlib::deserialize(
            "shape_predictor_68_face_landmarks.dat"
        )
        >> predictor;
    }
    catch (...)
    {
        std::cout
            << "Could not load the 68-point model."
            << std::endl;

        return -1;
    }

    dlib::cv_image<dlib::bgr_pixel>
        dlibImage(image);

    std::vector<dlib::rectangle>
        faces =
        detector(dlibImage);

    if (faces.empty())
    {
        std::cout
            << "No face detected."
            << std::endl;

        return -1;
    }

    for (int faceIndex = 0;
         faceIndex < faces.size();
         faceIndex++)
    {
        dlib::full_object_detection shape =
            predictor(
                dlibImage,
                faces[faceIndex]
            );

        std::vector<cv::Point>
            landmarks;

        for (int i = 0;
             i < 68;
             i++)
        {
            landmarks.push_back(
                cv::Point(
                    shape.part(i).x(),
                    shape.part(i).y()
                )
            );
        }

        FaceMeasurements measurements =
            measureFace(
                landmarks
            );

        classifyFaceShape(
            measurements
        );

        showResults(
            measurements
        );

        drawLandmarks(
            image,
            landmarks
        );

        drawMeasurementLines(
            image,
            landmarks
        );
    }

    cv::imshow(
        "Face Shape Detection",
        image
    );

    cv::waitKey(0);

    return 0;
}