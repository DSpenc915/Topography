#include "Topograph.h"

int main()
{
    //File names
    string inFileName = "output_USGS30m.asc";
    string outFileName1 = "map.png";
    string outFileName2 = "mapColor.png";
    string inFileName2 = "viz.USGS30m_hillshade.png";
    string outFile3 = "overlay_map.png";

    //Create topograph and picture
    Topograph topo(inFileName);
    Picture pic(topo.getWidth(), topo.getHeight());

    //draw and save b&w map
    topo.drawMap(pic);
    pic.save(outFileName1);

    //draw and save color map
    topo.drawMapColor(pic);
    pic.save(outFileName2);

    //transparent testing
    Picture pic2(inFileName2);

    topo.drawMapColorTrans(pic);
    topo.overlay(pic, pic2);
    pic.save(outFile3);

    return 0;
}
