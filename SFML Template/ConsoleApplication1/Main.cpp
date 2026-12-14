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
    

		   mario.setOrigin(60, 54); // علشان لما اعمل scale(-1,1) يبقي مركز الصورة في النص مش علي الشمال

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
            mario.setScale(1, 1);   // هترجع دي بقا علشان يبص الناحيه الثانيه 
            i++;
            i = i % 3;
            
            mario.setTextureRect(IntRect((i * 120), 0, 120, 108));
            mario.move(1, 0);

        }
        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
           // mario.setTexture(mTex1);     انت كنت بتخليه لما يجي تضغط على زرار الشمال بيعمل سيت تيكستر  اللي هو اصلا اساسه يمين وبعد كده يروح عامل ست سكيل شمال وبعدين يمين وبعدين يساعد كده شمال.  
			mario.setScale(-1, 1);    // setScale مش scale (-1,1)   يا اهوج 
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