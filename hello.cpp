#include<iostream>
#include<fstream>
#include<opencv2/opencv.hpp>
#include<vector>
#include<dlib/opencv.h>
#include<dlib/image_processing.h>
#include<dlib/image_processing/frontal_face_detector.h>
#include<filesystem>
#include<cmath>
using namespace std;
using namespace cv;
namespace fs = std::filesystem;
struct faces
{
    string gender;
    string shape;
    string image_name;
    double face_length;
    double forehead_width;
    double cheekbone_width;
    double jaw_width;
    double right_chin_length;
    double left_chin_length;
};

double calculate_distance(dlib::point p1, dlib::point p2)
{
    return sqrt(
        pow(p2.x()-p1.x(),2) +
        pow(p2.y()-p1.y(),2)
    );
}
void save_csv(faces data)
{
    bool file_exists = fs::exists("face_dataset.csv");

    ofstream file("face_dataset.csv", ios::app);

    if(!file_exists)
    {
        file
        << "Gender,"
        << "Shape,"
        << "Image,"
        << "FaceLength,"
        << "ForeheadWidth,"
        << "CheekboneWidth,"
        << "JawWidth,"
        << "LeftChinLength,"
        <<"RightChinLength"
        << endl;
    }


    file << data.gender << ","
         << data.shape << ","
         << data.image_name << ","
         << data.face_length << ","
         << data.forehead_width << ","
         << data.cheekbone_width << ","
         << data.jaw_width << ","
         << data.left_chin_length<<","
         <<data.right_chin_length
         << endl;


    file.close();
}


int main()
{
    string dataset_path = "images/";
    string predictor_path =
    "shape_predictor_68_face_landmarks.dat";

    dlib::frontal_face_detector detector =
    dlib::get_frontal_face_detector();

    dlib::shape_predictor predictor;

    dlib::deserialize(predictor_path)>> predictor;


    for(auto& gender_folder :
        fs::directory_iterator(dataset_path))
    {

        string gender =
        gender_folder.path()
        .filename()
        .string();

        for(auto& shape_folder :
            fs::directory_iterator(gender_folder.path()))
        {

            string shape =
            shape_folder.path()
            .filename()
            .string();

            for(auto& image_file :
                fs::directory_iterator(shape_folder.path()))
            {


                string image_path =
                image_file.path().string();



                Mat image =
                imread(image_path);



                if(image.empty())
                {
                    cout<<"Cannot open image\n";
                    continue;
                }

                dlib::cv_image<dlib::bgr_pixel>
                dlib_image(image);


                vector<dlib::rectangle> detected_faces =
                detector(dlib_image);



                if(detected_faces.size()==0)
                {
                    cout<<"No face found: "
                    <<image_path
                    <<endl;

                    continue;
                }


                dlib::full_object_detection points =
                predictor(
                    dlib_image,
                    detected_faces[0]
                );

                double faceLength =
                calculate_distance(
                    points.part(27),
                    points.part(8)
                );


                double foreheadWidth =
                calculate_distance(
                    points.part(17),
                    points.part(26)
                );


                double cheekboneWidth =
                calculate_distance(
                    points.part(2),
                    points.part(14)
                );


                double jawWidth =
                calculate_distance(
                    points.part(4),
                    points.part(12)
                );


                double leftchinLength =
                calculate_distance(
                    points.part(8),
                    points.part(11)
                );
                 double rightchinLength =
                calculate_distance(
                    points.part(8),
                    points.part(5)
                );


                faces data;
                data.gender = gender;
                data.shape = shape;
                data.image_name =
                image_file.path()
                .filename()
                .string();

                data.face_length = faceLength;
                data.forehead_width = foreheadWidth;
                data.cheekbone_width = cheekboneWidth;
                data.jaw_width = jawWidth;
                data.left_chin_length = leftchinLength;
                 data.right_chin_length = rightchinLength;
                save_csv(data);

                cout
                << "Processed: "
                << gender
                << " "
                << shape
                << " "
                << data.image_name
                << endl;

            }
        }
    }

    cout<<"Dataset collection completed";
    return 0;
}