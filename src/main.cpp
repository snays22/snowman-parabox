#include "Sol.hpp"
#include "Position.hpp"
#include "Case.hpp"
#include <SFML/Graphics.hpp>
#include<cstdlib>
#include<iostream>
using namespace std;


int main()
{
    
    Case c{Sol::Neige};
    cout<<c.estLibre()<<endl;

    sf::RenderWindow app (sf::VideoMode(800,600),"test");
    while(app.isOpen())
    {
        sf::Event event;
        while(app.pollEvent(event))
        {
            switch(event.type)
            {
                case sf::Event::Closed:
                    app.close(); break;
                    default: break;
        }
    }
        app.clear();
        app.display();
    }
    return EXIT_SUCCESS;



}
    