/*ViewPhoto.cpp
 Isbella Pantoja
 Task: click and show photo at points*/
 #include "viewphoto.h"

 //set to make no photo to be open
 ViewPhoto::ViewPhoto()
 {
    openPhoto = false;
    currentPhoto = "";
 }

 //select a photo to display
 void ViewPhoto::displayPhoto(std::string photo)
 {
    if (!photo.empty())
    {
        currentPhoto = photo;
        openPhoto = true;
    }
 }
 //close the diplayed photo
 void ViewPhoto::closePhoto()
 {
    openPhoto = false;
    currentPhoto = "";
 }
 bool ViewPhoto::isPhotoOpen()
 {
    return openPhoto;
 }
 //return to selected path
 std::string ViewPhoto::getPhoto()
 {
    return currentPhoto;
 }