#include<iostream>
#include<fstream>
#include<opencv2/opencv.hpp>
#include<vector>
#include<dlib/opencv.h>
#include<dlib/image_processing.h>
#include<dlib/image_processing/frontal_face_detector.h>
#include<filesystem>
#include<cmath>

const double PI=3.14159265358979323846;

using namespace std;
using namespace cv;
namespace fs = std::filesystem;

struct faces
{
    string gender;
    string shape;
    double face_length;
    double cheekbone_width;
    double jaw_width;
    double chin_angle;
    double face_ratio;
    double jaw_ratio;
};

double calculate_chin_angle(dlib::point p1, dlib::point p2,dlib::point p3)
{
    double v1x=p1.x()-p2.x();
    double v1y=p1.y()-p2.y();

    double v2x=p3.x()-p2.x();
    double v2y=p3.y()-p2.y();

    double prod=(v1x*v2x)+(v1y*v2y);

    double mag1=sqrt(v1x*v1x + v1y*v1y);
    double mag2=sqrt(v2x*v2x + v2y*v2y);

    if(mag1==0 || mag2==0)
    {
        return 0.0;
    }

    double cosine=prod/(mag1*mag2);

    if(cosine>1)
        cosine=1;

    if(cosine<-1)
        cosine=-1;

    double angle=acos(cosine)*180.0/PI;
    return angle;
}

double calculate_distance(dlib::point p1,dlib::point p2)
{
    return sqrt(
        pow(p2.x()-p1.x(),2)+
        pow(p2.y()-p1.y(),2)
    );
}

void save_csv(faces data)
{
    bool file_exists=fs::exists("face_dataset.csv");

    ofstream file("face_dataset.csv",ios::app);

    if(!file_exists)
    {
        file
        <<"Gender,"
        <<"Shape,"
        <<"FaceLength,"
        <<"CheekboneWidth,"
        <<"JawWidth,"
        <<"ChinAngle,"
        <<"FaceRatio,"
        <<"JawRatio"
        <<endl;
    }

    file<<data.gender<<","
        <<data.shape<<","
        <<data.face_length<<","
        <<data.cheekbone_width<<","
        <<data.jaw_width<<","
        <<data.chin_angle<<","
        <<data.face_ratio<<","
        <<data.jaw_ratio
        <<endl;

    file.close();
}

int main()
{
    string dataset_path="images/";

    string predictor_path=
    "shape_predictor_68_face_landmarks.dat";

    dlib::frontal_face_detector detector=
    dlib::get_frontal_face_detector();

    dlib::shape_predictor predictor;
    dlib::deserialize(predictor_path)>>predictor;

    int D=0,R=0,S=0,O=0;

    double TotalDFaceLength=0;
    double TotalDCheekboneWidth=0;
    double TotalDJawWidth=0;
    double TotalDChinAngle=0;
    double TotalDFaceRatio=0;
    double TotalDJawRatio=0;

    double TotalSFaceLength=0;
    double TotalSCheekboneWidth=0;
    double TotalSJawWidth=0;
    double TotalSChinAngle=0;
    double TotalSFaceRatio=0;
    double TotalSJawRatio=0;

    double TotalOFaceLength=0;
    double TotalOCheekboneWidth=0;
    double TotalOJawWidth=0;
    double TotalOChinAngle=0;
    double TotalOFaceRatio=0;
    double TotalOJawRatio=0;

    double TotalRFaceLength=0;
    double TotalRCheekboneWidth=0;
    double TotalRJawWidth=0;
    double TotalRChinAngle=0;
    double TotalRFaceRatio=0;
    double TotalRJawRatio=0;

    for(auto& gender_folder:fs::directory_iterator(dataset_path))
    {

        string gender=
        gender_folder.path()
        .filename()
        .string();

        for(auto& shape_folder:fs::directory_iterator(gender_folder.path()))
        {

            string shape=
            shape_folder.path()
            .filename()
            .string();

            for(auto& image_file:fs::directory_iterator(shape_folder.path()))
            {

                string image_path=
                image_file.path().string();

                Mat image=imread(image_path);

                if(image.empty())
                {
                    cout<<"Cannot open image\n";
                    continue;
                }

                dlib::cv_image<dlib::bgr_pixel> dlib_image(image);

                vector<dlib::rectangle> detected_faces=
                detector(dlib_image);

                if(detected_faces.size()==0)
                {
                    cout<<"No face found: "
                    <<image_path
                    <<endl;

                    continue;
                }

                dlib::full_object_detection points=
                predictor(
                    dlib_image,
                    detected_faces[0]
                );


                double faceLength=
                calculate_distance(
                    points.part(27),
                    points.part(8)
                );


                double cheekboneWidth=
                calculate_distance(
                    points.part(2),
                    points.part(14)
                );


                double jawWidth=
                calculate_distance(
                    points.part(4),
                    points.part(12)
                );


                double chinAngle=
                calculate_chin_angle(
                    points.part(5),
                    points.part(8),
                    points.part(11)
                );


                double faceRatio=0.0;
                double jawRatio=0.0;


                if(cheekboneWidth!=0)
                {
                    faceRatio=faceLength/cheekboneWidth;
                    jawRatio=jawWidth/cheekboneWidth;
                }


                if(shape=="Diamond")
                {
                    TotalDFaceLength+=faceLength;
                    TotalDCheekboneWidth+=cheekboneWidth;
                    TotalDJawWidth+=jawWidth;
                    TotalDChinAngle+=chinAngle;
                    TotalDFaceRatio+=faceRatio;
                    TotalDJawRatio+=jawRatio;
                    D++;
                }


                if(shape=="Round")
                {
                    TotalRFaceLength+=faceLength;
                    TotalRCheekboneWidth+=cheekboneWidth;
                    TotalRJawWidth+=jawWidth;
                    TotalRChinAngle+=chinAngle;
                    TotalRFaceRatio+=faceRatio;
                    TotalRJawRatio+=jawRatio;
                    R++;
                }


                if(shape=="Square")
                {
                    TotalSFaceLength+=faceLength;
                    TotalSCheekboneWidth+=cheekboneWidth;
                    TotalSJawWidth+=jawWidth;
                    TotalSChinAngle+=chinAngle;
                    TotalSFaceRatio+=faceRatio;
                    TotalSJawRatio+=jawRatio;
                    S++;
                }


                if(shape=="Oval")
                {
                    TotalOFaceLength+=faceLength;
                    TotalOCheekboneWidth+=cheekboneWidth;
                    TotalOJawWidth+=jawWidth;
                    TotalOChinAngle+=chinAngle;
                    TotalOFaceRatio+=faceRatio;
                    TotalOJawRatio+=jawRatio;
                    O++;
                }

                faces data;

                data.gender=gender;
                data.shape=shape;

                data.face_length=faceLength;
                data.cheekbone_width=cheekboneWidth;
                data.jaw_width=jawWidth;
                data.chin_angle=chinAngle;
                data.face_ratio=faceRatio;
                data.jaw_ratio=jawRatio;

                save_csv(data);

                cout<<"Processed: "
                    <<shape
                    <<endl;

            }
        }
    }
        cout << "\nAverage Values:\n";


    if(D>0)
    {
        cout<<"\nDiamond Shape Average\n";
        cout<<"Face Length: "<<TotalDFaceLength/D<<endl;
        cout<<"Cheekbone Width: "<<TotalDCheekboneWidth/D<<endl;
        cout<<"Jaw Width: "<<TotalDJawWidth/D<<endl;
        cout<<"Chin Angle: "<<TotalDChinAngle/D<<endl;
        cout<<"Face Ratio: "<<TotalDFaceRatio/D<<endl;
        cout<<"Jaw Ratio: "<<TotalDJawRatio/D<<endl;
    }

    if(O>0)
    {
        cout<<"\nOval Shape Average\n";
        cout<<"Face Length: "<<TotalOFaceLength/O<<endl;
        cout<<"Cheekbone Width: "<<TotalOCheekboneWidth/O<<endl;
        cout<<"Jaw Width: "<<TotalOJawWidth/O<<endl;
        cout<<"Chin Angle: "<<TotalOChinAngle/O<<endl;
        cout<<"Face Ratio: "<<TotalOFaceRatio/O<<endl;
        cout<<"Jaw Ratio: "<<TotalOJawRatio/O<<endl;
    }

    if(R>0)
    {
        cout<<"\nRound Shape Average\n";
        cout<<"Face Length: "<<TotalRFaceLength/R<<endl;
        cout<<"Cheekbone Width: "<<TotalRCheekboneWidth/R<<endl;
        cout<<"Jaw Width: "<<TotalRJawWidth/R<<endl;
        cout<<"Chin Angle: "<<TotalRChinAngle/R<<endl;
        cout<<"Face Ratio: "<<TotalRFaceRatio/R<<endl;
        cout<<"Jaw Ratio: "<<TotalRJawRatio/R<<endl;
    }

    if(S>0)
    {
        cout<<"\nSquare Shape Average\n";
        cout<<"Face Length: "<<TotalSFaceLength/S<<endl;
        cout<<"Cheekbone Width: "<<TotalSCheekboneWidth/S<<endl;
        cout<<"Jaw Width: "<<TotalSJawWidth/S<<endl;
        cout<<"Chin Angle: "<<TotalSChinAngle/S<<endl;
        cout<<"Face Ratio: "<<TotalSFaceRatio/S<<endl;
        cout<<"Jaw Ratio: "<<TotalSJawRatio/S<<endl;
    }

    cout<<"\nDataset collection completed";
    return 0;
}