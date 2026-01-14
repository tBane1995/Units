#include "objects.hpp"
#define PI 3.14159265358979323846


GameObject::GameObject( string name, float x, float y, float radius )
{
    this->name = name;
    this->x = x;
    this->y = y;
    this->radius = radius;
}

GameObject::~GameObject()
{
   
}

bool GameObject::collisionWithPoint( float px, float py )
{
    if( pow( px - x, 2 ) + pow( py - y, 2 ) < radius * radius )
         return true;
    else
         return false;
   
}

bool GameObject::collisionWithRectangle( float rx, float ry, float rwidth, float rheight )
{
    float radians = atan2( ry - y, rx - x );
    float xx = x + radius * cos( radians );
    float yy = y + radius * sin( radians );
   
    if( xx > rx - rwidth / 2.0f && xx < rx + rwidth / 2.0f && yy > ry - rheight / 2.0f && yy < ry + rheight / 2.0f )
         return true;
    else
         return false;
   
}

void GameObject::update()
{
   
}

void GameObject::render( sf::RenderWindow * window )
{
    window->draw( * shape );
}

Rocks::Rocks( string name, float x, float y )
    : GameObject( name, x, y, 32.0f )
{
    this->value = rand() %( 100 - 50 ) + 50;
   
    // shape of Building
    shape = new sf::CircleShape( radius );
    shape->setOrigin( radius, radius );
    shape->setPosition( x, y );
    shape->setFillColor( sf::Color( 64.0f, 64.0f, 64.0f ) );
    shape->setOutlineThickness( 4.0f );
    shape->setOutlineColor( sf::Color( 16.0f, 16.0f, 16.0f ) );
}

Rocks::~Rocks()
{
   
}

void Rocks::update()
{
   
}

void Rocks::render( sf::RenderWindow * window )
{
    window->draw( * shape );
}

Building::Building( string name, float x, float y )
    : GameObject( name, x, y, 64.0f )
{
    // shape of Building
    shape = new sf::CircleShape( radius );
    shape->setOrigin( radius, radius );
    shape->setPosition( x, y );
    shape->setFillColor( sf::Color( 64.0f, 64.0f, 64.0f ) );
    shape->setOutlineThickness( 4.0f );
    shape->setOutlineColor( sf::Color( 16.0f, 16.0f, 16.0f ) );
}

Building::~Building()
{
   
}

void Building::update()
{
   
}

void Building::render( sf::RenderWindow * window )
{
    window->draw( * shape );
}

Villager::Villager( string name, float x, float y )
    : GameObject( name, x, y, 16.0f )
{
    this->angle = 0.0f;
   
    this->moveSpeed = 3.0f;
    this->range = 32.0f;
   
    isSelected = false;
   
    // shape of villager
    shape = new sf::CircleShape( radius );
    shape->setOrigin( radius, radius );
    shape->setPosition( x, y );
    shape->setFillColor( sf::Color( 128.0f, 128.0f, 128.0f ) );
    shape->setOutlineThickness( 4.0f );
    shape->setOutlineColor( sf::Color( 16.0f, 16.0f, 16.0f ) );
   
    rangeShape = new sf::CircleShape( range );
    rangeShape->setOrigin( range, range );
    rangeShape->setPosition( x, y );
    rangeShape->setFillColor( sf::Color( 128.0f, 48.0f, 48.0f, 128.0f ) );
    rangeShape->setOutlineThickness( 4.0f );
    rangeShape->setOutlineColor( sf::Color( 128.0f, 16.0f, 16.0f, 128.0f ) );
   
    state = states::waiting;
   
    target = NULL;
    target_x = target_y = 0;
   
    base = nullptr;
    haveResources = 0;
   
   
}

Villager::~Villager()
{
   
}

void Villager::update()
{
    if( state == states::goToLocation )
    {
        if( target_x == x && target_y == y )
        {
            state = states::waiting;
        }
        // if ( distance < speed )
        else if( pow( target_x - x, 2 ) + pow( target_y - y, 2 ) < moveSpeed * moveSpeed )
        {
            float radians = atan2( target_y - y, target_x - x );
            x = target_x;
            y = target_y;
            angle = radians * 180.0f / PI;
        }
        else
        {
            float radians = atan2( target_y - y, target_x - x );
            x += moveSpeed * cos( radians );
            y += moveSpeed * sin( radians );
            angle = radians * 180.0f / PI;
        }
       
    }
    else if( state == states::goToGameObject )
    {
       
        // if ( distance < range )
        if( pow( target->x - x, 2 ) + pow( target->y - y, 2 ) > pow( range + target->radius, 2 ) )
        {
            float radians = atan2( target->y - y, target->x - x );
            x += moveSpeed * cos( radians );
            y += moveSpeed * sin( radians );
            angle = radians * 180.0f / PI;
        }
       
       
    }
    else if( state == states::gathering )
    {
        if( haveResources >= 50.0f )
        {
            if( pow( base->x - x, 2 ) + pow( base->y - y, 2 ) < pow( base->radius + range, 2 ) )
            {
                // jezeli w zasiegu bazy - oddaj surowce
                haveResources = 0.0f;
            }
            else
            {
                // idz do bazy
                float radians = atan2( base->y - y, base->x - x );
                x += moveSpeed * cos( radians );
                y += moveSpeed * sin( radians );
                angle = radians * 180.0f / PI;
            }
        }
        else
        {
            if( pow( target->x - x, 2 ) + pow( target->y - y, 2 ) < pow( range + target->radius, 2 ) )
            {
                // jezeli surowce w zasiegu - zbieraj surowce
                haveResources += 1.0f;
                //target->value -= 1.0f;
            }
            else
            {
                // idz po surowce
                float radians = atan2( target->y - y, target->x - x );
                x += moveSpeed * cos( radians );
                y += moveSpeed * sin( radians );
                angle = radians * 180.0f / PI;
            }
        }
       
       
    }
   
    // Shape
    shape->setPosition( x, y );
    rangeShape->setPosition( x, y );
   
    if( isSelected == true )
         shape->setFillColor( sf::Color( 128.0f, 48.0f, 48.0f ) );
    else
         shape->setFillColor( sf::Color( 128.0f, 128.0f, 128.0f ) );
   
}

void Villager::render( sf::RenderWindow * window )
{
    window->draw( * rangeShape );
    window->draw( * shape );
}