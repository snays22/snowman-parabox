#include "Sol.hpp"
#include "Position.hpp"
#include "Monde.hpp"
#include "Case.hpp"
#include <SFML/Graphics.hpp>
#include<cstdlib>
#include<iostream>
using namespace std;


int main()
{
    Monde monde{0,5,3};
    monde[{4,2}].setSol(Sol::Mur);
    if(monde[{4,2}].getSol() == Sol::Mur)
            cout<<"yes";
    try
    {
        monde[{5,9}];
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    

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
    