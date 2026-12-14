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





void set_animation(float& timer, float deltaTime, int& counter,
    Sprite& sprite, int frameCount, int frameWidth, int frameHeight, int yOffset)
{


    timer += deltaTime;
    if (timer >= 0.17f)
    {
        // reset timer and update the counter to move to the next frame
        timer = 0.f;
        // update the counter to move to the next frame, wrapping around using modulo
        counter = (counter + 1) % frameCount;

        // update the texture rectangle of the sprite to display the current frame
        sprite.setTextureRect(IntRect(counter * frameWidth, yOffset, frameWidth, frameHeight));
    }
}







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

    //

    Texture mTex;
    mTex.loadFromFile("mario walk animation F.png");
    Sprite mario;
    mario.setTexture(mTex);
    mario.setTextureRect(IntRect(0, 0, 120, 108));
    mario.setPosition(0, 770);


    Texture mTex1;
    mTex1.loadFromFile("mario walk animation.png");
    Sprite mario1;
    mario1.setTexture(mTex1);
    mario1.setPosition(0, 770);


    Texture mtex2;
    mtex2.loadFromFile("mario jump.png");


    Clock gClk;
    float dTime = 0.0f;
    float speed = 500.0f;
    const float gravity = 100.0f;
    float jump = 50;
    float voly = 0;
    int i = 0;

    

    //mario.setTextureRect(IntRect(0,0))



    float anicount = 0;

    mario.setOrigin(60, 0); // علشان لما اعمل scale(-1,1) يبقي مركز الصورة في النص مش علي الشمال

    Event event;
    while (window.isOpen())
    {
        dTime = gClk.restart().asSeconds();

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

           
        }
        

        if (Keyboard::isKeyPressed(Keyboard::Right))
        {
            mario.setScale(1, 1);   // هترجع دي بقا علشان يبص الناحيه الثانيه 


            mario.move(1 * dTime * speed, 0);

            set_animation(anicount, dTime, i, mario, 3, 120, 108, 0);
        }
        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
            // mario.setTexture(mTex1);     انت كنت بتخليه لما يجي تضغط على زرار الشمال بيعمل سيت تيكستر  اللي هو اصلا اساسه يمين وبعد كده يروح عامل ست سكيل شمال وبعدين يمين وبعدين يساعد كده شمال.  
            mario.setScale(-1, 1);    // setScale مش scale (-1,1)   يا اهوج 

            set_animation(anicount, dTime, i, mario, 3, 120, 108, 0);


            mario.move(-1 * dTime * speed, 0);

        }
        if (Keyboard::isKeyPressed(Keyboard::Space))
        {
            voly = -jump;

			mario.setTexture(mtex2, true);    // true علشان لما يروح يعمل سيت تيكستر  علي صورة النطه ميعملش ريستارت للانيميشن بتاعه ويخليه يفضل زي ما هو
           


            //set_animation(anicount, dTime, i, mario, 3, 120, 108, 0);
        }
            voly += gravity * dTime;
            mario.move(0, voly * dTime);

        if (mario.getPosition().y >= 770)
        {
			mario.setPosition(mario.getPosition().x, 770);         // علشان ميعديش الارض ويقف علي الارض بالظبط 
            voly = 0;
            mario.setTexture(mTex);
            mario.setTextureRect(IntRect(i * 120, 0, 120, 108));
        }

        window.clear();
        window.draw(back);
        window.draw(stage);
        window.draw(mario);
        window.display();

    }

    return 0;
}