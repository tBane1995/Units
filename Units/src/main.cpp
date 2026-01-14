#include <iostream>
#include <vector>


#include <SFML/Graphics.hpp>
using namespace std;

#include "objects.hpp"

sf::RenderWindow * window;

std::vector < Rocks * > rocks;
std::vector < Building * > buildings;
std::vector < Villager * > villagers;
std::vector < Villager * > selectedVillagers;



bool cursor_press;
float cursor_start_x, cursor_start_y, cursor_end_x, cursor_end_y; // positions of cursor
float select_x1, select_x2, select_y1, select_y2; // using to dragArea shape
sf::RectangleShape * dragArea;

void deselectVillagers()
{
    for( auto & sv: selectedVillagers )
    {
        sv->isSelected = false;
    }
   
    selectedVillagers.clear();
}

void selectVillagers( float x, float y )
{
    selectedVillagers.clear();
   
    for( auto & v: villagers )
    {
        if( v->collisionWithPoint( x, y ) )
        if( v->isSelected )
        {
            v->isSelected = false;
        }
        else
        {
            v->isSelected = true;
        }
       
        // adding selected villagers to "selectedVillagers list"
        if( v->isSelected )
             selectedVillagers.push_back( v );
       
    }
   
}

void selectVillagers( float x, float y, float width, float height )
{
    for( auto & v: villagers )
    {
        if( v->collisionWithRectangle( x, y, width, height ) )
             v->isSelected = true;
       
        // adding selected villagers to "selectedVillagers list"
        if( v->isSelected )
             selectedVillagers.push_back( v );
       
    }
}

void setTargetForVillagers( float x, float y )
{
    GameObject * target = NULL;
   
    for( auto & r: rocks )
    if( r->collisionWithPoint( x, y ) )
         target = r;
   
    for( auto & v: villagers )
    if( v->collisionWithPoint( x, y ) )
         target = v;
   
    for( auto & b: buildings )
    if( b->collisionWithPoint( x, y ) )
         target = b;
   
   
   
    if( target == NULL )
    {
        for( auto & sv: selectedVillagers )
        {
            sv->state = states::goToLocation;
            sv->target_x = x;
            sv->target_y = y;
        }
    }
    else
    {
        // target == villager
        for( auto & sv: selectedVillagers )
        {
            if( sv != target )
            {
                if( target->name == "Rocks" )
                {
                    sv->state = states::gathering;
                    sv->base = buildings[ 0 ];
                    sv->target = target;
                }
                else
                {
                    sv->state = states::goToGameObject;
                    sv->target = target;
                }
            }
           
        }
       
       
    }
   
   
}

void updateVillagers()
{
    float d;
   
    // odpychanie villagerow od skał
    for( auto & v: villagers )
    for( auto & r
        : rocks )
    {
        d = sqrt( pow( v->x - r->x, 2.0f ) + pow( v->y - r->y, 2.0f ) );
        if( d < v->radius + r->radius && d > 0.0f )
        {
            v->x +=( v->x - r->x ) *( v->radius + r->radius - d ) /( d * 2 );
            v->y +=( v->y - r->y ) *( v->radius + r->radius - d ) /( d * 2 );
        }
    }
   
    // odpychanie villagerow od budynków
    for( auto & v: villagers )
    for( auto & b
        : buildings )
    {
        d = sqrt( pow( v->x - b->x, 2.0f ) + pow( v->y - b->y, 2.0f ) );
        if( d < v->radius + b->radius && d > 0.0f )
        {
            v->x +=( v->x - b->x ) *( v->radius + b->radius - d ) /( d * 2 );
            v->y +=( v->y - b->y ) *( v->radius + b->radius - d ) /( d * 2 );
        }
    }
   
    // odpychanie sie villagerów
    for( auto & v1: villagers )
    for( auto & v2
        : villagers )
    {
        d = sqrt( pow( v1->x - v2->x, 2.0f ) + pow( v1->y - v2->y, 2.0f ) );
        if( d < v1->radius + v2->radius && d > 0.0f )
        {
            // wzór na odpychanie się obiektów
            // sf::Vector2f v = (v1 - v2) * (v1->radius + v2->radius - d) / (d * 2);
           
            v1->x +=( v1->x - v2->x ) *( v1->radius + v2->radius - d ) /( d * 2 );
            v1->y +=( v1->y - v2->y ) *( v1->radius + v2->radius - d ) /( d * 2 );
           
            v2->x -=( v1->x - v2->x ) *( v1->radius + v2->radius - d ) /( d * 2 );
            v2->y -=( v1->y - v2->y ) *( v1->radius + v2->radius - d ) /( d * 2 );
        }
    }
   
    for( auto & v: villagers )
         v->update();
   
}

void renderRocks( sf::RenderWindow * window )
{
    for( auto & r: rocks )
         r->render( window );
   
}

void renderBuildings( sf::RenderWindow * window )
{
    for( auto & b: buildings )
         b->render( window );
   
}

void renderVillagers( sf::RenderWindow * window )
{
    for( auto & v: villagers )
         v->render( window );
   
}

int main()
{
    window = new sf::RenderWindow( sf::VideoMode( 720, 480 ), "village" );
    window->setFramerateLimit( 60 );
   
    rocks.clear();
    buildings.clear();
    villagers.clear();
    selectedVillagers.clear();
   
    // add rocks
    rocks.push_back( new Rocks( "Rocks", 100, 150 ) );
    rocks.push_back( new Rocks( "Rocks", 150, 350 ) );
    rocks.push_back( new Rocks( "Rocks", 400, 50 ) );
    rocks.push_back( new Rocks( "Rocks", 600, 200 ) );
   
    // add building
    buildings.push_back( new Building( "village", 360, 240 ) );
   
    // add units
    villagers.push_back( new Villager( "Odyn", 100, 100 ) );
    villagers.push_back( new Villager( "Uruk", 200, 100 ) );
    villagers.push_back( new Villager( "Harc", 200, 300 ) );
    villagers.push_back( new Villager( "Zahn", 150, 250 ) );
    villagers.push_back( new Villager( "Orho", 250, 350 ) );
    villagers.push_back( new Villager( "Zefir", 200, 150 ) );
    villagers.push_back( new Villager( "Ragnar", 550, 250 ) );
   
   
    // cursor and drag area
    cursor_press = false;
    cursor_end_x = cursor_start_x = sf::Mouse::getPosition( * window ).x;
    cursor_end_y = cursor_start_y = sf::Mouse::getPosition( * window ).y;
    select_x2 = select_x1 = cursor_end_x;
    select_y2 = select_y1 = cursor_end_y;
    dragArea = new sf::RectangleShape();
    dragArea->setFillColor( sf::Color( 48.0f, 48.0f, 128.0f, 128.0f ) );
   
   
    while( window->isOpen() )
    {
        // EVENTS
        sf::Event ev;
        while( window->pollEvent( ev ) )
        {
            cursor_press = false;
           
            if( ev.type == sf::Event::Closed )
                 window->close();
           
            if( ev.type == sf::Event::MouseButtonPressed && sf::Mouse::isButtonPressed( sf::Mouse::Left ) && sf::Keyboard::isKeyPressed( sf::Keyboard::LShift ) )
            {
                cursor_end_x = cursor_start_x = sf::Mouse::getPosition( * window ).x;
                cursor_end_y = cursor_start_y = sf::Mouse::getPosition( * window ).y;
                selectVillagers( cursor_end_x, cursor_end_y );
            }
            else if( ev.type == sf::Event::MouseButtonPressed && sf::Mouse::isButtonPressed( sf::Mouse::Left ) )
            {
                // LPM
                // Left Pressed
                cursor_end_x = cursor_start_x = sf::Mouse::getPosition( * window ).x;
                cursor_end_y = cursor_start_y = sf::Mouse::getPosition( * window ).y;
                deselectVillagers();
                selectVillagers( cursor_end_x, cursor_end_y );
            }
            else if( ev.type == sf::Event::MouseButtonPressed && sf::Mouse::isButtonPressed( sf::Mouse::Right ) )
            {
                // PPM
                // set the target for units
               
                setTargetForVillagers(
                sf::Mouse::getPosition( * window ).x,
                sf::Mouse::getPosition( * window ).y
                );
            }
            else if( ev.type == sf::Event::MouseMoved && sf::Mouse::isButtonPressed( sf::Mouse::Left ) )
            {
                // select area
                cursor_press = true;
                cursor_end_x = sf::Mouse::getPosition( * window ).x;
                cursor_end_y = sf::Mouse::getPosition( * window ).y;
               
                select_x1 = cursor_start_x; select_x2 = cursor_end_x;
                select_y1 = cursor_start_y; select_y2 = cursor_end_y;
               
                if( cursor_start_x > cursor_end_x )
                     swap( select_x1, select_x2 );
               
                if( cursor_start_y > cursor_end_y )
                     swap( select_y1, select_y2 );
               
                float x =( select_x1 + select_x2 ) / 2.0f;
                float y =( select_y1 + select_y2 ) / 2.0f;
                float w = select_x2 - select_x1;
                float h = select_y2 - select_y1;
               
                deselectVillagers();
                selectVillagers( cursor_end_x, cursor_end_y );
                selectVillagers( x, y, w, h );
            }
           
            dragArea->setPosition( select_x1, select_y1 );
            dragArea->setSize( sf::Vector2f( select_x2 - select_x1, select_y2 - select_y1 ) );
        }
       
       
        // UPDATES
        updateVillagers(); // move
       
       
        // RENDERS
        window->clear( sf::Color( 48.0f, 96.0f, 48.0f ) );
        renderRocks( window );
        renderBuildings( window );
        renderVillagers( window );
       
        if( cursor_press )
             window->draw( * dragArea );
       
        window->display();
    }
    return 0;
}