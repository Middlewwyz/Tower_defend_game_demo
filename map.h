#ifndef _MAP_H_
#define _MAP_H_

#include"route.h"
#include"tile.h"
#include<vector>
#include<string>
#include<sstream>
#include<fstream>
#include<SDL2/SDL.h>
#include<unordered_map>

class Map{

public:
typedef std::unordered_map<int Route> SpawnerRoutePool;

public:
    Map() = default;
    ~Map() = default;

    bool load(const std::string& path){
        std::ifstream file(path);
        if(!file.good())return false;

        Tilemap tile_map_temp;

        int idx_x=-1;
        int idx_y=-1;

        std::string str_line;
        while(std::getline(file,str_line)){
        str_line = trim_string(str_line);
        if(str_line.empty() || str_line[0] == '#')continue;
        
        idx_x = -1,idx_y++;
        tile_map_temp.emplace_back();

        std::string str_tile;
        std::istringstream str_stream(str_line);
        while(std::getline(str_stream,str_tile,',')){
            idx_x++;
            tile_map_temp[idx_y].emplace_back();
            Tile& tile = tile_map_temp[idx_y][idx_x];
            load_tile -from_string(tile,str_tile);

        }

    }
    file.close();
    if(tile_map_temp.empty()||tile_map_temp[0].empty())return false;
    tile_map = tile_map_temp;

generate_map_cache();

    return true;
}

    size_t get_width() const{
        return tile_map.empty() ? 0 : tile_map[0].size();
    }
    size_t get_height() const{
        return tile_map.size();
    }

    const Tile& get_tile() const{
        return tile_map;
    }

    const SDL_Point& get_idx_home() const{
        return idx_home;
    }

    const SpawnerRoutePool& get_spawner_route_pool() const{
        return spawner_route_pool;
    }

    void place_tower(const SDL_Point& idx_tile){
    tile_map[idx_tile.y][idx_tile.x].has_tower = true;
    }

private:
    Tilemap tile_map;
    SDL_Point idx_home={0};
    SpawnerRoutePool spawner_route_pool;

private:
    std::string trim_string(const std::string& str){
        size_t first = str.find_first_not_of(" \t");
        size_t last = str.find_last_not_of(" \t");
        if(first == std::string::npos || last == std::string::npos)return "";
        return str.substr(first,last-first+1);
    }

    void load_tile_string(Tile& tile,const std::string& str){

        std::string str_tidy = trim_string(str);
        std::string str_value;
        std::vector<int> values;
        std::stringstream str_stream(str_tidy);

        while(std::getline(str_stream,str_value,'\\'))
        {
            int value;
            try{
            values.push_back(std::stoi(str_value));
        }
        catch(const std::invalid_argument&){
            value=-1;
        }
        values.push_back(value);
        }
    tile.terrian = (values.size() <1|| values[0]<0) ? 0: values[0];
    tile.decoration = (values.size() <2) ? -1: values[1];
    tile.direction = (Tile::Direction)((values.size() <3|| values[2]<0) ? 0: values[2]);
    tile.special_flag = (values.size() <4) ? -1: values[3];
    }


    void generate_map_cache(){
        for(int y=0;y<get_height();y++){
            for(int x=0;x<get_width();x++){
                const Tile& tile = tile_map[y][x];
                if(tile.special_flag<0) continue;
                if(tile.special_flag == 0)
                {
                    idx_home.x=x;
                    idx_home.y=y;
                }
                else{
                    spawner_route_pool.emplace(tile.special_flag,Route(tile_map,{x,y}));
                }
                

    }
        }
    }




};



#endif