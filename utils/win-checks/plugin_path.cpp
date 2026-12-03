// Fails on unpatched Windows when the plugin directory contains a non-ASCII
// character. Plugins are loaded with LoadLibraryA.
// Exit 0 only when at least one .input plugin registers.

#include <mapnik/datasource_cache.hpp>

#include <iostream>
#include <string>

int main(int argc, char** argv)
{
    std::string plugin_dir = argc > 1 ? argv[1] : "C:/tést/mapnik/input";
    try
    {
        bool ok = mapnik::datasource_cache::instance().register_datasources(plugin_dir);
        auto names = mapnik::datasource_cache::instance().plugin_names();
        if (!ok || names.empty())
        {
            std::cerr << "no plugins from " << plugin_dir << "\n";
            return 1;
        }
        for (auto const& name : names)
            std::cout << name << "\n";
        return 0;
    }
    catch (std::exception const& ex)
    {
        std::cerr << ex.what() << "\n";
        return 1;
    }
}
