#ifndef _ROUTE_
#define _ROUTE_

#include"tile.h"
#include<SDL2/SDL.h>
#include<vector>
class Route{

public:
typedef std::vector<SDL_Point> IdxList;

public:
Route() = default;

Route(const TileMap& map,const SDL_Point& idx_origin){
    size_t width_map = map[0].size();
    size_t heigh_map = map.size();
    SDL_Point idx_next = idx_origin;

    while(true)
    {
       if(idx_next.x>=with_map|| idx_next.y>=heigh_map) break;

       if(check_duplicate_idx(idx_next)) break;
       else Idx_list.push_back(idx_next);
   
       bool is_next_idx_exit = true;
         const Tile& tile = map[idx_next.y][idx_next.x];

         if(tile.special_flag == 0) break;
            switch(tile.direction)
            {
                case Tile::Direction::Up:
                    idx_next.y--;
                    break;
                case Tile::Direction::Down:
                    idx_next.y++;
                    break;
                case Tile::Direction::Left:
                    idx_next.x--;
                    break;
                case Tile::Direction::Right:
                    idx_next.x++;
                    break;
                default:
                    is_next_idx_exit = false;
                    break;
            }

            if(!is_next_idx_exit) break;

    }
}

~Route() =default;

const IdxList& get_idx_list() const{
    return Idx_list;
}

private:
IdxList Idx_list;

private:
bool check_duplicate_idx(const SDL_Point& target_idx)
{
    for(const SDL_Point& idx:idx_list)
    {
        if(idx.x==target_idx.x && idx.y==target_idx.y)
        return true;
    }
    return false;
}



}




#endif