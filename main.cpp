#include <iomanip>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>
#include "game.cpp"
using namespace std;

int counter(string dad) {
    ifstream wegoFile(dad);
    string line;
    int count = 0;
    if (wegoFile.is_open())
    {
        while (wegoFile.peek() != EOF)
        {
            getline(wegoFile, line);
            count++;
        }
        wegoFile.close();
    }
    return count;

}

class board {
private:
    int height;
    int width;
    int bombs;
    int themFlags;
    vector<tile> theBombs;
    map<int, vector<int>> newBombs;
public:
    board(string file) {
        string temp;
        ifstream board(file);
        getline(board, temp);
        width = stoi(temp);
        getline(board, temp);
        height = stoi(temp);
        getline(board, temp);
        bombs = stoi(temp);

        game theGam(width, height, bombs);
        theBombs = theGam.goBackBomb();
    }
    void reloadBoard(string file) {
        string temp;
        bombs = 0;
        ifstream board(file);
        int howMuch = counter(file);
        vector<int> theOneZe;
        map<int, vector<int>> storage;

        for (int i = 0; i < howMuch; i++) {
            getline(board, temp);
            for (int x = 0; x < temp.length(); x++) {
                int tem = temp[x] - '0';
                theOneZe.push_back(tem);
                if (tem == 1) {
                    bombs++;
                }
            }
            storage.emplace(i, theOneZe);
            theOneZe.clear();
        }        
        newBombs = storage;
    }
    void resetBoardSmile() {
        string file = "boards/config.cfg";
        string temp;
        ifstream board(file);
        getline(board, temp);
        width = stoi(temp);
        getline(board, temp);
        height = stoi(temp);
        getline(board, temp);
        bombs = stoi(temp);
    }
    
    int getHiiii() {
        return height;
    }
    int getWiddy() {
        return width;
    }
    int getBooooo() {
        return bombs;
    }
    vector<tile> themBomBom() {
        return theBombs;
    }
    map<int, vector<int>> getNewBombs() {
        return newBombs;
    }
};

int main()
{
    int height = 0;
    int width = 0;
    int bombs = 0;
    int themFlags = 0;
    int realTiles = 0;
    int nonBombs = 0;

    bool debugMode = false;
    bool restart = false;
    bool num1 = false;
    bool num2 = false;
    bool num3 = false;
    bool dead = false;
    bool win = false;

    board aClassName("boards/config.cfg");
    height = aClassName.getHiiii();
    width = aClassName.getWiddy();
    bombs = aClassName.getBooooo();
    game theGame(width, height, bombs);
    vector<tile> theBombs = aClassName.themBomBom();
    nonBombs = width * height;
    nonBombs -= bombs;

    sf::RenderWindow window(sf::VideoMode(32*width, 32*height+64), "Minesweeper");

    sf::Mouse mousy;

    sf::Sprite hide;
    sf::Texture hi;
    hi.loadFromFile("images/tile_hidden.png");
    hide.setTexture(hi);
    sf::Sprite show;
    sf::Texture sh;
    sh.loadFromFile("images/tile_revealed.png");
    show.setTexture(sh);

    sf::Sprite bomb;
    sf::Texture bo;
    bo.loadFromFile("images/mine.png");
    bomb.setTexture(bo);

    sf::Sprite fwag;
    sf::Texture fwa;
    fwa.loadFromFile("images/flag.png");
    fwag.setTexture(fwa);

    sf::Sprite negNum;
    sf::Texture nom;
    nom.loadFromFile("images/digits.png");
    negNum.setTextureRect(sf::Rect<int>(210, 0, 21, 32)); //210 is neg start
    negNum.setTexture(nom);
    sf::Sprite num100;
    nom.loadFromFile("images/digits.png");
    num100.setTextureRect(sf::Rect<int>(0, 0, 21, 32)); //210 is neg start
    num100.setTexture(nom);
    sf::Sprite num10;
    nom.loadFromFile("images/digits.png");
    num10.setTextureRect(sf::Rect<int>(0, 0, 21, 32)); //210 is neg start
    num10.setTexture(nom);
    sf::Sprite num;
    nom.loadFromFile("images/digits.png");
    num.setTextureRect(sf::Rect<int>(0, 0, 21, 32)); //210 is neg start
    num.setTexture(nom);
  
    sf::Sprite face;
    sf::Texture fa;
    fa.loadFromFile("images/face_happy.png");
    face.setTexture(fa);

    sf::Sprite debug;
    sf::Texture de;
    de.loadFromFile("images/debug.png");
    debug.setTexture(de);

    sf::Sprite test;
    sf::Texture te;
    te.loadFromFile("images/test_1.png");
    test.setTexture(te);

    sf::Sprite test2;
    sf::Texture te2;
    te2.loadFromFile("images/test_2.png");
    test2.setTexture(te2);

    sf::Sprite test3;
    sf::Texture te3;
    te3.loadFromFile("images/test_3.png");
    test3.setTexture(te3);

    sf::Sprite minNum1;
    sf::Sprite minNum2;
    sf::Sprite minNum3;
    sf::Sprite minNum4;
    sf::Sprite minNum5;
    sf::Sprite minNum6;
    sf::Sprite minNum7;
    sf::Sprite minNum8;
    sf::Texture noom1;
    sf::Texture noom2;
    sf::Texture noom3;
    sf::Texture noom4;
    sf::Texture noom5;
    sf::Texture noom6;
    sf::Texture noom7;
    sf::Texture noom8;
    noom1.loadFromFile("images/number_1.png");
    noom2.loadFromFile("images/number_2.png");
    noom3.loadFromFile("images/number_3.png");
    noom4.loadFromFile("images/number_4.png");
    noom5.loadFromFile("images/number_5.png");
    noom6.loadFromFile("images/number_6.png");
    noom7.loadFromFile("images/number_7.png");
    noom8.loadFromFile("images/number_8.png");
    minNum1.setTexture(noom1);
    minNum2.setTexture(noom2);
    minNum3.setTexture(noom3);
    minNum4.setTexture(noom4);
    minNum5.setTexture(noom5);
    minNum6.setTexture(noom6);
    minNum7.setTexture(noom7);
    minNum8.setTexture(noom8);
    
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::MouseButtonPressed) {
                if (event.key.code == sf::Mouse::Right) {
                    if (win == false) {
                        sf::Vector2i mousition = mousy.getPosition(window);
                        int x = 0;
                        x = theGame.findXY(mousition.x, mousition.y);
                        if (x != -1) {
                            if (debugMode) {
                                if (theBombs.at(x).getFlag() == false && theBombs.at(x).getVis() == false && theBombs.at(x).getBoom() == false) {
                                    theBombs.at(x).setFlag(true);
                                    theGame.addCounti();
                                    themFlags = theGame.getCounti();
                                }
                                else if (theBombs.at(x).getFlag() == true && theBombs.at(x).getBoom() == false) {
                                    theBombs.at(x).setFlag(false);
                                    theGame.minCounti();
                                    themFlags = theGame.getCounti();
                                }
                            }
                            else {
                                if (theBombs.at(x).getFlag() == false && theBombs.at(x).getVis() == false) {
                                    theBombs.at(x).setFlag(true);
                                    theGame.addCounti();
                                    themFlags = theGame.getCounti();
                                }
                                else if (theBombs.at(x).getFlag() == true) {
                                    theBombs.at(x).setFlag(false);
                                    theGame.minCounti();
                                    themFlags = theGame.getCounti();
                                }
                            }
                            int boFlagRat = bombs - themFlags;
                        }
                    }
                }
                else if (event.key.code == sf::Mouse::Left) {
                    sf::Vector2i mousition = mousy.getPosition(window);
                    int x = 0;
                    x = theGame.findXY(mousition.x, mousition.y);
                    if (x != -1) {
                        if (!win) {
                            if (theBombs.at(x).getVis() == false && theBombs.at(x).getFlag() == false && theBombs.at(x).getBoom() == true) {
                                dead = true;
                            }
                            else if (theBombs.at(x).getVis() == false && theBombs.at(x).getFlag() == false && theBombs.at(x).getBoom() == false) {
                                theGame.updateWherBo(theBombs);
                                theGame.exposeThem(x);
                                theBombs = theGame.goBackBomb();
                                realTiles = theGame.howManReal();
                            }
                        }
                    }
                    else {
                        int center = width / 2;
                        if (mousition.x > center * 32 - 32 && mousition.x < center * 32 + 32) {
                            restart = true;
                        }
                        else if (mousition.x > center * 32 + 96 && mousition.x < center * 32 + 160) {
                            if (debugMode == true) {
                                debugMode = false;
                            }
                            else if(debugMode == false) {
                                debugMode = true;
                            }
                        }
                        else if (mousition.x > center * 32 + 160 && mousition.x < center * 32 + 224) {
                            num1 = true;
                        }
                        else if (mousition.x > center * 32 + 224 && mousition.x < center * 32 + 288) {
                            num2 = true;
                        }
                        else if (mousition.x > center * 32 + 288 && mousition.x < center * 32 + 352) {
                            num3 = true;
                        }
                    }
                }
            }
        }
        
        realTiles = theGame.howManReal();
        window.clear(sf::Color::White);
       
        if (restart || num1 || num2 || num3) {
            themFlags = 0;
            bombs = 0;
            realTiles = 0;
            nonBombs = 0;
            num100.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
            num10.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
            num.setTextureRect(sf::Rect<int>(0, 0, 21, 32));

            if (num1) {
                aClassName.reloadBoard("boards/testboard1.brd");
                map<int, vector<int>> bomboi = aClassName.getNewBombs();
                theGame.numBoardBomb(bomboi);
                bombs = aClassName.getBooooo();
            }
            else if (num2) {
                aClassName.reloadBoard("boards/testboard2.brd");
                map<int, vector<int>> bomboi = aClassName.getNewBombs();
                theGame.numBoardBomb(bomboi);
                bombs = aClassName.getBooooo();
            }
            else if (num3) {
                aClassName.reloadBoard("boards/testboard3.brd");
                map<int, vector<int>> bomboi = aClassName.getNewBombs();
                theGame.numBoardBomb(bomboi);
                bombs = aClassName.getBooooo();
            }
            else if(restart) {
                aClassName.resetBoardSmile();
                bombs = aClassName.getBooooo();
                theGame.reloadBoard(bombs);
            }
            theBombs = theGame.goBackBomb();
            nonBombs = width * height;
            nonBombs -= bombs;
            restart = false;
            num1 = false;
            num2 = false;
            num3 = false;
            dead = false;
            win = false;
        }
        
        
        if (debugMode == false && dead == false && win == false) {
            int x = 0;
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    hide.setPosition(j * 32, i * 32);
                    show.setPosition(j * 32, i * 32);
                    bomb.setPosition(j * 32, i * 32);
                    fwag.setPosition(j * 32, i * 32);
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getVis() == true) {
                        window.draw(show);
                        if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getBoom() == true) {
                            window.draw(bomb);
                        }
                        else if (theBombs.at(x).getHowManBomie() > 0) {
                            if (theBombs.at(x).getHowManBomie() == 1) {
                                minNum1.setPosition(j * 32, i * 32);
                                window.draw(minNum1);
                            } 
                            else if (theBombs.at(x).getHowManBomie() == 2) {
                               minNum2.setPosition(j * 32, i * 32);
                               window.draw(minNum2);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 3) {
                                minNum3.setPosition(j * 32, i * 32);
                                window.draw(minNum3);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 4) {
                                minNum4.setPosition(j * 32, i * 32);
                                window.draw(minNum4);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 5) {
                                minNum5.setPosition(j * 32, i * 32);
                                window.draw(minNum5);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 6) {
                                minNum6.setPosition(j * 32, i * 32);
                                window.draw(minNum6);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 7) {
                                minNum7.setPosition(j * 32, i * 32);
                                window.draw(minNum7);
                            }
                            else {
                                minNum8.setPosition(j * 32, i * 32);
                                window.draw(minNum8);
                            }
                        }
                    }
                    else {
                        if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getBoom() == true) {
                            window.draw(bomb);
                        }
                        window.draw(hide);
                    }
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getFlag() == true) {
                        window.draw(fwag);
                    }
                    x++;
                }
            }
        }
        else if (dead == true) {
            int x = 0;
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    hide.setPosition(j * 32, i * 32);
                    show.setPosition(j * 32, i * 32);
                    bomb.setPosition(j * 32, i * 32);
                    fwag.setPosition(j * 32, i * 32);
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getVis() == true || theBombs.at(x).getBoom() == true) {
                        window.draw(show);
                        if (theBombs.at(x).getHowManBomie() > 0) {
                            if (theBombs.at(x).getHowManBomie() == 1) {
                                minNum1.setPosition(j * 32, i * 32);
                                window.draw(minNum1);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 2) {
                                minNum2.setPosition(j * 32, i * 32);
                                window.draw(minNum2);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 3) {
                                minNum3.setPosition(j * 32, i * 32);
                                window.draw(minNum3);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 4) {
                                minNum4.setPosition(j * 32, i * 32);
                                window.draw(minNum4);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 5) {
                                minNum5.setPosition(j * 32, i * 32);
                                window.draw(minNum5);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 6) {
                                minNum6.setPosition(j * 32, i * 32);
                                window.draw(minNum6);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 7) {
                                minNum7.setPosition(j * 32, i * 32);
                                window.draw(minNum7);
                            }
                            else {
                                minNum8.setPosition(j * 32, i * 32);
                                window.draw(minNum8);
                            }
                        }
                    }
                    else {
                        window.draw(hide);
                    }
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getBoom() == true) {
                        window.draw(bomb);
                    }
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getFlag() == true) {
                        window.draw(fwag);
                    }
                    x++;
                }
            }
        }
        else if (win) {
            int x = 0;
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    hide.setPosition(j * 32, i * 32);
                    show.setPosition(j * 32, i * 32);
                    bomb.setPosition(j * 32, i * 32);
                    fwag.setPosition(j * 32, i * 32);
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getVis() == true) {
                        window.draw(show);
                        if (theBombs.at(x).getHowManBomie() > 0) {
                            if (theBombs.at(x).getHowManBomie() == 1) {
                                minNum1.setPosition(j * 32, i * 32);
                                window.draw(minNum1);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 2) {
                                minNum2.setPosition(j * 32, i * 32);
                                window.draw(minNum2);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 3) {
                                minNum3.setPosition(j * 32, i * 32);
                                window.draw(minNum3);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 4) {
                                minNum4.setPosition(j * 32, i * 32);
                                window.draw(minNum4);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 5) {
                                minNum5.setPosition(j * 32, i * 32);
                                window.draw(minNum5);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 6) {
                                minNum6.setPosition(j * 32, i * 32);
                                window.draw(minNum6);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 7) {
                                minNum7.setPosition(j * 32, i * 32);
                                window.draw(minNum7);
                            }
                            else {
                                minNum8.setPosition(j * 32, i * 32);
                                window.draw(minNum8);
                            }
                        }
                    }
                    else {
                        window.draw(hide);
                    }
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getBoom() == true) {
                        window.draw(fwag);
                    }
                    x++;
                }
            }
        }
        else {
            int x = 0;
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    hide.setPosition(j * 32, i * 32);
                    show.setPosition(j * 32, i * 32);
                    bomb.setPosition(j * 32, i * 32);
                    fwag.setPosition(j * 32, i * 32);
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getVis() == true || theBombs.at(x).getBoom() == true) {
                        window.draw(show);  
                        if (theBombs.at(x).getHowManBomie() > 0) {
                            if (theBombs.at(x).getHowManBomie() == 1) {
                                minNum1.setPosition(j * 32, i * 32);
                                window.draw(minNum1);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 2) {
                                minNum2.setPosition(j * 32, i * 32);
                                window.draw(minNum2);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 3) {
                                minNum3.setPosition(j * 32, i * 32);
                                window.draw(minNum3);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 4) {
                                minNum4.setPosition(j * 32, i * 32);
                                window.draw(minNum4);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 5) {
                                minNum5.setPosition(j * 32, i * 32);
                                window.draw(minNum5);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 6) {
                                minNum6.setPosition(j * 32, i * 32);
                                window.draw(minNum6);
                            }
                            else if (theBombs.at(x).getHowManBomie() == 7) {
                                minNum7.setPosition(j * 32, i * 32);
                                window.draw(minNum7);
                            }
                            else {
                                minNum8.setPosition(j * 32, i * 32);
                                window.draw(minNum8);
                            }
                        }
                    }
                    else {
                        window.draw(hide);
                    }
                    if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getBoom() == true) {
                        window.draw(bomb);
                    }
                    else if (theBombs.at(x).getWidth() == j && theBombs.at(x).getHeight() == i && theBombs.at(x).getBoom() == false && theBombs.at(x).getFlag() == true) {
                        window.draw(fwag);
                    }
                    x++;
                }
            }
        }

        //num100.setTextureRect(sf::Rect<int>(0, 0, 21, 32)); is zero
        int bombFlagRat = bombs - themFlags;
        if (bombFlagRat > 99) {
            stringstream ss;
            ss << bombFlagRat;
            string temp = ss.str();
            int tem = temp[0] - '0';
            num100.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));

            tem = temp[1] - '0';
            num10.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));

            tem = temp[2] - '0';
            num.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));
        }
        else if (bombFlagRat > 9) {
            num100.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
            stringstream ss;
            ss << bombFlagRat;
            string temp = ss.str();
            int tem = temp[0] - '0';
            num10.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));

            tem = temp[1] - '0';
            num.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));
        }
        else if(bombFlagRat >= 0) {
            num100.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
            num10.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
            stringstream ss;
            ss << bombFlagRat;
            string temp = ss.str();
            int tem = temp[0] - '0';
            num.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));
        }
        else {
            int negativeFlags = abs(bombFlagRat);
            negNum.setPosition(11, height * 32); //21 pix wide
            window.draw(negNum);
            if (negativeFlags > 99) {
                stringstream ss;
                ss << negativeFlags;
                string temp = ss.str();
                int tem = temp[0] - '0';
                num100.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));

                tem = temp[1] - '0';
                num10.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));

                tem = temp[2] - '0';
                num.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));
            }
            else if (negativeFlags > 9) {
                num100.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
                stringstream ss;
                ss << negativeFlags;
                string temp = ss.str();
                int tem = temp[0] - '0';
                num10.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));

                tem = temp[1] - '0';
                num.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));
            }
            else if (negativeFlags >= 0) {
                num100.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
                num10.setTextureRect(sf::Rect<int>(0, 0, 21, 32));
                stringstream ss;
                ss << negativeFlags;
                string temp = ss.str();
                int tem = temp[0] - '0';
                num.setTextureRect(sf::Rect<int>(tem * 21, 0, 21, 32));
            }
            
        }
        if (realTiles == nonBombs) {
            win = true;
        }

        num100.setPosition(32,height*32); //21 pix wide
        window.draw(num100);
        num10.setPosition(53, height * 32);
        window.draw(num10);
        num.setPosition(74, height * 32);
        window.draw(num);

        if (dead == true) {
            fa.loadFromFile("images/face_lose.png");
        }
        else if (dead == false && win == true) {
            fa.loadFromFile("images/face_win.png");
        }
        else {
            fa.loadFromFile("images/face_happy.png");
        }
        int center = width / 2;
        face.setPosition(center * 32 - 32, height * 32);
        window.draw(face);

        debug.setPosition(center * 32 + 96, height * 32);
        window.draw(debug);

        test.setPosition(center * 32 + 160, height * 32);
        window.draw(test);
        test2.setPosition(center * 32 + 224, height * 32);
        window.draw(test2);
        test3.setPosition(center * 32 + 288, height * 32);
        window.draw(test3);


        window.display();
    }
    return 0;
}
