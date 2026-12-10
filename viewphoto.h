/*click to show photo points
 Isabella Pantoja
 */
#ifndef VIEWPHOTO_H
#define VIEWPHOTO_H
#include <string>

class ViewPhoto 
{
    private:
        bool openPhoto;
        std::string currentPhoto;
    public:
        ViewPhoto();
        void displayPhoto(std::string photo);
        void closePhoto();
        bool isPhotoOpen();
        std::string getPhoto();
};
#endif