// Fails on unpatched Windows: mapnik::setup() is not called, and autosetup
// is compiled out, so a PNG marker cannot be read.
// Exit 0 only when a saturated marker pixel is drawn and a TTF was registered.

#include <mapnik/agg_renderer.hpp>
#include <mapnik/datasource_cache.hpp>
#include <mapnik/font_engine_freetype.hpp>
#include <mapnik/image_util.hpp>
#include <mapnik/load_map.hpp>
#include <mapnik/map.hpp>
#include <mapnik/mapnik.hpp>

#include <cstdlib>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>

namespace {

unsigned char kMarkerPng[] = {
    0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48, 0x44, 0x52, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x08, 0x02, 0x00, 0x00, 0x00, 0x90, 0x77, 0x53, 0xde, 0x00, 0x00, 0x00, 0x0c, 0x49,
    0x44, 0x41, 0x54, 0x78, 0x9c, 0x63, 0xf8, 0xcf, 0xc0, 0x00, 0x00, 0x03, 0x01, 0x01, 0x00, 0xc9, 0xfe, 0x92, 0xef,
    0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4e, 0x44, 0xae, 0x42, 0x60, 0x82};

bool saturated(unsigned pixel)
{
    unsigned c0 = pixel & 255u;
    unsigned c1 = (pixel >> 8) & 255u;
    unsigned c2 = (pixel >> 16) & 255u;
    unsigned hi = std::max(c0, std::max(c1, c2));
    unsigned lo = std::min(c0, std::min(c1, c2));
    return hi > 180 && lo < 60 && (hi - lo) > 120;
}

} // namespace

int main(int argc, char** argv)
{
    std::string plugin_dir = argc > 1 ? argv[1] : "plugins/input";
    std::string font_file = argc > 2 ? argv[2] : "C:/Windows/Fonts/arial.ttf";
    std::string marker = "win-check-marker.png";
    {
        std::ofstream out(marker, std::ios::binary);
        out.write(reinterpret_cast<char const*>(kMarkerPng), sizeof kMarkerPng);
    }
    try
    {
        // No mapnik::setup() unless WIN_CHECK_SETUP is set: Windows does not
        // autosetup, so the unset run is the failing case.
        if (std::getenv("WIN_CHECK_SETUP"))
            mapnik::setup();
        if (!mapnik::freetype_engine::register_font(font_file))
        {
            std::cerr << "font not registered: " << font_file << "\n";
            return 1;
        }
        if (!mapnik::datasource_cache::instance().register_datasources(plugin_dir))
        {
            std::cerr << "no plugins in " << plugin_dir << "\n";
            return 1;
        }
        std::string xml =
            "<Map srs='+proj=longlat +datum=WGS84' background-color='black'>"
            "<Style name='s'><Rule>"
            "<MarkersSymbolizer file='win-check-marker.png' width='16' height='16' allow-overlap='true'/>"
            "<TextSymbolizer face-name='Arial Regular' size='14' fill='white' allow-overlap='true'>'hi'</TextSymbolizer>"
            "</Rule></Style>"
            "<Layer name='l' srs='+proj=longlat +datum=WGS84'>"
            "<StyleName>s</StyleName>"
            "<Datasource>"
            "<Parameter name='type'>geojson</Parameter>"
            "<Parameter name='inline'>{\"type\":\"Point\",\"coordinates\":[0,0]}</Parameter>"
            "</Datasource></Layer></Map>";
        mapnik::Map map(64, 64);
        mapnik::load_map_string(map, xml, true, ".");
        map.zoom_to_box(mapnik::box2d<double>(-1, -1, 1, 1));
        mapnik::image_rgba8 image(64, 64);
        mapnik::agg_renderer<mapnik::image_rgba8> ren(map, image);
        ren.apply();
        unsigned hits = 0;
        for (unsigned y = 0; y < image.height(); ++y)
        {
            for (unsigned x = 0; x < image.width(); ++x)
            {
                if (saturated(image(x, y)))
                    ++hits;
            }
        }
        if (hits == 0)
        {
            std::cerr << "no marker pixel\n";
            return 1;
        }
        std::cout << "marker pixels " << hits << "\n";
        return 0;
    }
    catch (std::exception const& ex)
    {
        std::cerr << ex.what() << "\n";
        return 1;
    }
}
