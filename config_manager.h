#ifndef _CONFIG_MANAGER_H_
#define _CONFIG_MANAGER_H_

#include<SDL2/SDL.h>
#include<string>
#include<iostream>
#include<fstream>
#include<sstream>
#include<cJson/cJson.h>
#include"manager.h"
#include"game_manager.h"
#include"resource_manager.h"
#include"map.h"

class ConfigManager: public Manager<ConfigManager>
{
    friend class Manager<ConfigManager>;

public:
struct BasicTemplate{
    std::string window_title="country gaurding";
    int window_width=800;
    int window_height=600;

};

struct PlayerTemplate{
    std::string name="player";
    double speed=3;
    double normal_attack_interval=0.5;
    double normal_attack_damage=0;
    double skill_interval=10;
    double skile_damage=1;

};

struct TowerTemplate{
    std::string name="tower";
    double interval[10]={1};
    double damage[10]={25};
    double view_range[10]={25};
    double cost[10]={50};
    double upgrade_cost[9]={75};
};

struct EnemyTemplate{
    std::string name="enemy";
    double hp = 100
    double speed=2;
    double damage=1;
    double reward_ratio=0.5;
    double recover_interval=10;
    double recover_range=0;
    double recover_intensity=25;
};

public:
Map map;

protected:
     ConfigManager()=defualt;
    ~ConfigManager()=default;
    


}

#endif