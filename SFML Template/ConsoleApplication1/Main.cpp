#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <SFML/Audio.hpp>
#include <sstream>
#include <iomanip>
#include "Main.h"
using namespace std;
using namespace sf;

int main()
{
    
    
       RenderWindow window = { VideoMode(1440,900)," Mo " };


       Texture backGround;
       backGround.loadFromFile("platform-video-game-background_398492-15385.png");
       
       Sprite back;
       back.setTexture(backGround);
       back.setPosition(0, 10);
       back.setScale(2.5, 2.5);

       Texture stageTex;
       stageTex.loadFromFile("stage_elemnts1.png");
           Sprite stage;
           stage.setTexture(stageTex);
           stage.setPosition(2, 620);
           stage.setScale(1.15, 1.15);

    
           Texture mTex;
           mTex.loadFromFile("mario walk animation F.png");
           Sprite mario;
           mario.setTexture(mTex);
           mario.setPosition(0, 770);


           Texture mTex1;
           mTex1.loadFromFile("mario walk animation.png");
           Sprite mario1;
           mario1.setTexture(mTex1);
           mario1.setPosition(0, 770);

           Clock gClk;
           float dTime = 0;


           int i = 0;
    

    Event event;
    while (window.isOpen())
    {
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            
        }

        if (Keyboard::isKeyPressed(Keyboard::Right))
        {
            //mario.scale(1, 1);
            i++;
            i = i % 3;
            
            mario.setTextureRect(IntRect((i * 120), 0, 120, 108));
            mario.move(1, 0);

        }
        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
            mario.setTexture(mTex1);
            mario.scale(-1,1);
            i++;
            i = i % 3;
            mario.setTextureRect(IntRect((i * 120), 0, 120, 108));
            mario.move(-1, 0);

        }
        

        dTime = gClk.restart().asSeconds();

        window.clear();
        window.draw(back);
        window.draw(stage);
        window.draw(mario);
        window.display();

    }
    
    return 0;
}