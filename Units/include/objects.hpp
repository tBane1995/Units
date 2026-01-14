#ifndef objects_hpp
#define objects_hpp

#include <iostream>
#include <SFML/Graphics.hpp>
using namespace std;

class GameObject
{
public:
    float x, y, radius;
    string name;
    sf::CircleShape * shape;
   
    GameObject( string, float, float, float );
    ~GameObject();
    bool collisionWithPoint( float, float );
    bool collisionWithRectangle( float, float, float, float );
    virtual void update();
    virtual void render( sf::RenderWindow * );
};

class Rocks
    : public GameObject
{
public:
    string name;
    int value;
   
    Rocks( string, float, float );
    ~Rocks();
    virtual void update();
    virtual void render( sf::RenderWindow * );
};

class Building
    : public GameObject
{
public:
    string name;
   
    Building( string, float, float );
    ~Building();
    virtual void update();
    virtual void render( sf::RenderWindow * );
   
};

enum class states { waiting, goToLocation, goToGameObject, gathering };
enum class resourcesType { none, wood, rocks, gold };

class Villager
    : public GameObject
{
public:
    string name;
   
    float angle;
   
    // stats
    float moveSpeed; // speed of moving
    float range; // collectRange, attackRange
   
    // selecting
    bool isSelected;
   
    sf::CircleShape * rangeShape;
   
    states state;
    GameObject * target;
    float target_x, target_y;
   
    Building * base;
    float haveResources;
   
   
    Villager( string, float, float );
    ~Villager();
    virtual void update();
    virtual void render( sf::RenderWindow * );
   
};

#endif