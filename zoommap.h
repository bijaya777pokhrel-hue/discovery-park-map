/* Zoom in and out of map
* Isabella Pantoja
*/
#ifndef ZOOMMAP_H
#define ZOOMMAP_H

class ZoomMap
{
    private:
        float zoom;
        float minZoom;
        float maxZoom;
        float scroll;
    public:
    ZoomMap();
    void zoomIn();
    void zoomOut();
    void setZoom(float z);
    float getZoom();
};
#endif