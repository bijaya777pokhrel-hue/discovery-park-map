/*Task: zoom in and out of map
 * isabella Pantoja
 */
 #include "zoommap.h"
 ZoomMap::ZoomMap()
 {
    zoom = 0.3f;
    minZoom = 0.15f;
    maxZoom = 2.0f;
    scroll = 1.1f;
 }
 void ZoomMap::zoomOut()
 {
    setZoom(zoom / scroll);
 }
 void ZoomMap::zoomIn()
 {
    setZoom(zoom * scroll);
 }
 void ZoomMap::setZoom(float z)
 {
    if (z < minZoom)
    {
        z = minZoom;
    }
    if (z > maxZoom)
    {
        z = maxZoom;
    }
    zoom = z;
 }
 float ZoomMap::getZoom()
 {
    return zoom;
 }