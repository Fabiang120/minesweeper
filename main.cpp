#include <iostream>
#include <SFML/Graphics.hpp>
#include <string>
#include <fstream>
#include <random>
#include <set>
#include <SFML/System/Clock.hpp>
#include <chrono>
#include <cstdlib>
using namespace std;
using namespace chrono;


class User{
public:
    string name;
    string time_str;
    int time;
    User(string name, string time_str){
        this->name = name;
        this->time_str = time_str;
    }

};
class Tile {
public:
    sf::Sprite sprite;
    sf::Texture hiddenTexture;
    sf::Texture revealedTexture;
    sf::Texture mineTexture;
    sf::Texture flagTexture;
    sf::Texture numberTextures[8];
    sf::Sprite mineSprite;
    sf::Sprite Flag;
    sf::Sprite numberSprites[8];
    bool isMine;
    bool isFlagged;
    bool isRevealed;
    bool isMineVisible;
    int adjacentMines = 0;
    vector<Tile*> adjacent;
    sf::Vector2f position;
    unsigned int numRows;
    unsigned int numCols;
    int numofMines;
    // Intializes base tiles//
    // Sets up rows, num cols, hidden, revealed, mine, flag texture, sets minesprite texture//
    // Sets up ismine, revealed, flagged to false//
    // Adjacent mines to false //
    // Sets position of sprite and color //
    void initializeTile(unsigned int numRows, unsigned int numCols) {
        this->numRows = numRows;
        this->numCols = numCols;
        hiddenTexture.loadFromFile("files/images/tile_hidden.png");
        revealedTexture.loadFromFile("files/images/tile_revealed.png");
        mineTexture.loadFromFile("files/images/mine.png");
        flagTexture.loadFromFile("files/images/flag.png");
        for (int i = 1; i <= 8; i++) {
            std::string filename = "files/images/number_" + std::to_string(i) + ".png";
            numberTextures[i - 1].loadFromFile(filename);
        }
        mineSprite.setTexture(mineTexture);
        isMine = false;
        isRevealed = false;
        isFlagged = false;
        adjacentMines = 0;
        sprite.setTexture(hiddenTexture);
        mineSprite.setPosition(sprite.getPosition());
        mineSprite.setColor(sf::Color(255, 255, 255, 0));
    }
    // takes in number of mines//
    // Sets flag texture, sets flag position, is flagged true mines reduced //
    void placeFlag(int& mines) {
        Flag.setTexture(flagTexture);
        Flag.setPosition(sprite.getPosition());
        isFlagged = true;
        mines--;
    }
    // Takes in vector of tiles //
    // Sets up adjacent mines //
    void MakingAdjacent(vector<vector<Tile>> &tiles, int X, int Y, int col, int row) {
        for (int i = -1; i <= 1; i++){
            for (int j = -1; j <= 1; j++){
                if (i == 0 && j == 0) {continue; }
                int Col2 = X + j;
                int Row2 = Y +i;
                if(Row2 < 0 || Row2 >= row || Col2 < 0 || Col2 >= col){continue;}
                this->adjacent.push_back(&tiles[Col2][Row2]);
                if (tiles[Col2][Row2].isMine){this->adjacentMines++;}
            }
        }


    }
// If its revealed draw sprite, draw mine sprite if mine, if flag draw sprite and then draw flag //
    void draw(sf::RenderWindow& window) {
        if (isRevealed) {
            if (isMine) {
                window.draw(sprite);
                window.draw(mineSprite);
            } else {
                window.draw(sprite);
                drawNumberSprites(window);
            }
        } else {
            if (isFlagged) {
                window.draw(sprite);
                window.draw(Flag);
            } else {
                window.draw(sprite);
            }
        }
    }
    // Sets position of mine and revealed sprites to tile's position//
    // Then draws sprites with render window //
    void Draw_Mine(sf::RenderWindow& gameWindow,sf::Sprite mineSprites, sf::Sprite revealed){
        mineSprites.setPosition(this->position);
        revealed.setPosition(this->position);
        gameWindow.draw(revealed);
        gameWindow.draw(mineSprites);
    }
// Removes flags //
    void removeFlag(int& mines) {
        isFlagged = false;
        Flag.setTexture(sf::Texture());
        mines++;
    }
    //Draws revealed texture only //
    void drawnothing(sf::RenderWindow& window,sf::Sprite Revealsprite){
        Revealsprite.setPosition(this->position);
        window.draw(Revealsprite);
    }
    //Draws revealed tile with number //
    void drawRevealedTile(sf::RenderWindow& window,sf::Sprite number, sf::Sprite Reveal,Tile tile3){
        number.setPosition(this->position);
        Reveal.setPosition(this->position);
        window.draw(Reveal);
        window.draw(number);

    }
    // Draw numbers //
    void drawNumberSprites(sf::RenderWindow& window) {
        for (int i = 0; i < 8; i++) {
            if (numberSprites[i].getTexture() != nullptr) {
                window.draw(numberSprites[i]);
            }
        }
    }

    // Places the actual mines and calls making adjacent //
    void placeMines(vector<vector<Tile>>& tiles, int numMines) {
        for (int i = 0; i < numMines; i++) {
            int random1 = rand() % numRows;
            int random2 = rand() % numCols;
            tiles[random1][random2].isMine = true;
        }

        for (int i = 0; i < numRows; ++i) {
            for (int j = 0; j < numCols; ++j) {
                tiles[i][j].position = { static_cast<float>(((j)))*32, static_cast<float>(((i)))*32 };
                tiles[i][j].MakingAdjacent(tiles,i,j,numRows,numCols);
            }
        }
    }

};
// This reveals tiles if clicked //
// Increases tiles if revealed //
void Reveal_Tiles(Tile& tile, int& tiles){
    if (tile.adjacentMines == 0 && !tile.isRevealed && !tile.isFlagged){
        tile.isRevealed = true;
        tiles++;


        for (int i =0; i < tile.adjacent.size(); i++) {
            if (!tile.adjacent[i]->isMine) {
                Reveal_Tiles(*tile.adjacent[i], tiles);
            }
        }
    }
    else{
        for (int i = 0; i< tile.adjacent.size(); i++){
            if(!tile.isRevealed && !tile.isFlagged){
                tile.isRevealed = true;
                tiles++;

            }
        }
    }
}

void digit(sf::RenderWindow &game_window, sf::Sprite &digitss, int num) {
    digitss.setTextureRect(sf::IntRect(21 * num, 0, 21, 32));
    game_window.draw(digitss);
}

bool if_won(vector<vector<Tile>>& tiles, int rows, int cols){
    int counter = 0;
    for (int i = 0 ; i < rows; i++){
        for (int j = 0; j < cols; j++){
            if (!tiles[i][j].isRevealed && !tiles[i][j].isMine){
                counter++;
            }
        }
    }
    return counter == 0 ;
}

void leaderboardhighscore(int rows, int cols, string time, string player, vector<User>& users, vector<basic_string<char>>& firstline){
    if (time.length() < 3) {
        return;
    }
    string n = time.substr(0, 2) + time.substr(3, 2);
    int playerinput = stoi(n);
    for (int i = 0; i < 5; i++){
        if (users[i].time_str.length() < 3) {
            continue;
        }
        string firststring = users[i].time_str.substr(0,2) + users[i].time_str.substr(3,2);
        int firstinteger = stoi(firststring);
        if(playerinput < firstinteger){
            User thisuser(time, player + '*');
            auto it = users.begin() +i;
            users.insert(it, thisuser);
            users.pop_back();
            users.erase(users.begin()+4);
            auto it2 = firstline.begin()+i;
            firstline.insert(it2,(time + ',' + player) );
            firstline.pop_back();
            ofstream file("files/leaderboard.txt");
            for (const auto & line : firstline){
                file<< line << endl;
            }
            file.close();
            break;
        }
    }
}


void setText(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
    text.setPosition(sf::Vector2f(x, y));
}


int main() {

    bool game_over = false;
    bool game_win = false;
    int numMines;
    int nummineholder;

    sf::Texture revealedTexture;
    revealedTexture.loadFromFile("files/images/tile_revealed.png");
    sf::Sprite revealed;
    revealed.setTexture(revealedTexture);

    sf::Texture mineTexture;
    mineTexture.loadFromFile("files/images/mine.png");
    sf::Sprite mineSprite;
    mineSprite.setTexture(mineTexture);
    unsigned int numRows;
    unsigned int numCols;
    // Reads config //
    ifstream configFile("files/board_config.cfg");
    if (configFile.is_open()) {
        string line;
        if (std::getline(configFile, line)) {
            numCols = stoi(line);
        }
        if (getline(configFile, line)) {
            numRows = stoi(line);
        }
        if (std::getline(configFile, line)) {
            numMines = stoi(line);
            nummineholder = numMines;
        }
    }


    sf::RenderWindow window(sf::VideoMode((numCols * 32), (numRows * 32) + 100), "Welcome Window");
    sf::Font font;
    if (!font.loadFromFile("files/font.ttf")) {
    }


    int height2 = numRows* 16 + 50;
    int width2 = numCols * 16;
    sf::Text text4("LEADERBOARD",font, 20);
    text4.setStyle(sf::Text::Bold | sf::Text::Underlined);
    text4.setFillColor(sf::Color::White);
    setText(text4, width2/2.0f, height2/2.0f - 120);
    fstream leaderboardFile("files/leaderboard.txt");

    string leaderboard_string;
    vector <string> highscores;
    vector <string> linesorigin;
    while(getline( leaderboardFile,leaderboard_string)){
        linesorigin.push_back(string(leaderboard_string));
        string token;
        int pos = 0;
        while((pos = leaderboard_string.find(',')) != string::npos){
            token = leaderboard_string.substr(0, pos);
            highscores.push_back(token);
            leaderboard_string.erase(0, pos+1);
        }
        highscores.push_back(leaderboard_string);
    }


    string leaderboardt = "1.\t" + highscores[0] + "\t"+ highscores[1] + "\n\n" + "2.\t" + highscores[2] + "\t"+ highscores[3]+ "\n\n" + "3.\t" + highscores[4] + "\t"+ highscores[5]+ "\n\n" + "4.\t" + highscores[6] + "\t"+ highscores[7]+ "\n\n" + "5.\t" + highscores[8] + "\t"+ highscores[9]+ "\n\n";
    sf::Text textstart(leaderboardt, font, 18);
    setText(textstart, width2/2.0f, height2/2.0f + 20);
    textstart.setStyle(sf::Text::Bold);

    vector<User> users;
    User user1(highscores[1], highscores[0]);
    users.push_back(user1);

    User user2(highscores[3], highscores[2]);
    users.push_back(user2);

    User user3(highscores[5], highscores[4]);
    users.push_back(user3);

    User user4(highscores[7], highscores[6]);
    users.push_back(user4);

    User user5(highscores[9], highscores[8]);
    users.push_back(user5);
    leaderboardFile.close();

    sf::Text text;
    text.setFont(font);
    text.setString("WELCOME TO MINESWEEPER!");
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::White);
    text.setStyle(sf::Text::Bold | sf::Text::Underlined);
    sf::FloatRect textBounds = text.getLocalBounds();
    sf::Vector2f windowCenter(window.getSize().x / 2.f, window.getSize().y / 2.f);
    text.setPosition((window.getSize().x - textBounds.width) / 2.f,
                     (window.getSize().y - textBounds.height) / 2.f - 150);

    sf::Text text2;
    text2.setFont(font);
    text2.setString("Enter your name:");
    text2.setCharacterSize(20);
    text2.setFillColor(sf::Color::White);
    text2.setStyle(sf::Text::Bold);
    sf::FloatRect textBounds2 = text2.getLocalBounds();
    text2.setPosition((window.getSize().x - textBounds2.width) / 2.f,
                      (window.getSize().y - textBounds2.height) / 2.f - 75);

    sf::String playerName;
    sf::Text inputText;
    inputText.setFont(font);
    inputText.setCharacterSize(18);
    inputText.setStyle(sf::Text::Bold);
    inputText.setFillColor(sf::Color::Yellow);
    sf::FloatRect bounds = inputText.getGlobalBounds();
    inputText.setPosition((window.getSize().x - bounds.width) / 2.f, (window.getSize().y - bounds.height) / 2.f - 45);

    bool backspace = false;
    bool ifboardopen=false;
    int revealtiles = 0;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::TextEntered) {
                if (playerName.getSize() < 10 && std::isalpha(event.text.unicode)) {
                    char entered = static_cast<char>(event.text.unicode);
                    entered = std::tolower(entered);
                    playerName += entered;
                    backspace = false;
                } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && playerName.getSize() >= 1) {
                    window.close();
                    break;
                }
                inputText.setString(playerName + "|");
            } else if (event.type == sf::Event::Closed) {
                window.close();
                return 0;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace) && playerName.getSize() > 0 && !backspace) {
                playerName.erase(playerName.getSize() - 1, 1);
                inputText.setString(playerName + "|");
                backspace = true;
            } else if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Backspace)) {
                backspace = false;
            }
            if (inputText.getString().getSize() > 0 &&
                inputText.getString()[inputText.getString().getSize() - 1] != '|') {
                inputText.setString(playerName + "|");
            } else if (inputText.getString().getSize() == 0) {
                inputText.setString("|");
            }
            if (!playerName.isEmpty() && playerName[0] >= 'a' && playerName[0] <= 'z') {
                playerName[0] = std::toupper(playerName[0]);
            }
            for (int i = 1; i < playerName.getSize(); ++i) {
                if (!std::isalpha(playerName[i])) {
                    playerName.erase(i, 1);
                    --i;
                    break;
                } else {
                    playerName[i] = std::tolower(playerName[i]);
                }
            }
        }
        sf::FloatRect bounds = inputText.getGlobalBounds();
        inputText.setPosition((window.getSize().x - bounds.width) / 2.f,
                              (window.getSize().y - bounds.height) / 2.f - 45);
        window.clear(sf::Color::Blue);
        window.draw(text);
        window.draw(text2);
        window.draw(inputText);
        window.display();
    }
    sf::RenderWindow newWindow(sf::VideoMode((numCols * 32), (numRows * 32) + 100), "Game Window");
    sf::Texture happy;
    if (!happy.loadFromFile("files/images/face_happy.png")) {
    }

    sf::Texture happywin;
    if (!happywin.loadFromFile("files/images/face_win.png")) {
    }

    sf::Sprite happys(happy);
    happys.setPosition(((numCols / 2.0) * 32) - 32, 32 * ((numRows) + 0.5f));

    sf::Texture debug;
    if (!debug.loadFromFile("files/images/debug.png")) {
    }
    sf::Sprite debugs(debug);
    debugs.setPosition((numCols * 32) - 304, 32 * ((numRows) + 0.5f));

    sf::Texture lboard;
    if (!lboard.loadFromFile("files/images/leaderboard.png")) {
    }
    sf::Sprite boards(lboard);
    boards.setPosition((numCols * 32) - 176, 32 * ((numRows) + 0.5f));

// Creates my tiles //
    vector<vector<Tile>> tiles(numRows, vector<Tile>(numCols));
    for (unsigned int i = 0; i < numRows; ++i) {
        for (unsigned int j = 0; j < numCols; ++j) {
            Tile &tile = tiles[i][j];
            tile.position = sf::Vector2f(j, i);
            tile.initializeTile(numRows, numCols);
            tile.sprite.setPosition(j * 32, i * 32);
        }
    }
    // Calls place mines and places them //
    tiles[0][0].placeMines(tiles, numMines);

    sf::Texture play;
    if (!play.loadFromFile("files/images/play.png")) {
    }
    sf::Sprite plays(play);
    plays.setPosition((numCols * 32) - 240, 32 * ((numRows) + 0.5f));

    sf::Texture pause;
    if (!pause.loadFromFile("files/images/pause.png")) {
    }
    sf::Sprite pauseSprite(pause);



    sf::Texture num1;
    if (!num1.loadFromFile("files/images/number_1.png")) {
    }
    sf::Sprite number1;
    number1.setTexture(num1);
    sf::Texture num2;
    if (!num2.loadFromFile("files/images/number_2.png")) {
    }
    sf::Sprite number2;
    number2.setTexture(num2);
    sf::Texture num3;
    if (!num3.loadFromFile("files/images/number_3.png")) {
    }
    sf::Sprite number3;
    number3.setTexture(num3);
    sf::Texture num4;
    if (!num4.loadFromFile("files/images/number_4.png")) {
    }
    sf::Sprite number4;
    number4.setTexture(num4);
    sf::Texture num5;
    if (!num5.loadFromFile("files/images/number_5.png")) {
    }
    sf::Sprite number5;
    number5.setTexture(num5);
    sf::Texture num6;
    if (!num6.loadFromFile("files/images/number_6.png")) {
    }
    sf::Sprite number6;
    number6.setTexture(num6);
    sf::Texture num7;
    if (!num7.loadFromFile("files/images/number_7.png")) {
    }
    sf::Sprite number7;
    number7.setTexture(num7);
    sf::Texture num8;
    if (!num8.loadFromFile("files/images/number_8.png")) {
    }
    sf::Sprite number8;
    number8.setTexture(num8);
    sf::Texture sad;
    if (!sad.loadFromFile("files/images/face_lose.png")) {
    }

    sf::Texture Flag;
    if (!Flag.loadFromFile("files/images/flag.png")) {
    }
    sf::Sprite Flag2;
    Flag2.setTexture(Flag);

    sf::Texture digits;
    if (!digits.loadFromFile("files/images/digits.png")) {
    }

    sf::Sprite digitss(digits);
    sf::Sprite digitss2(digits);


    bool minesrevealed = false;
    sf::Sprite numSprite;

    sf::Clock clock;
    clock.restart();

/*
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            tiles[i][j].calculateAdjacentMines(tiles);
        }
    }
    */

    bool debugClicked = false;
    bool debugging = false;

    int num_1 = 0;
    int num_2 = 0;
    int num_3 = 0;
    int num_4 = 0;

    int clock1 = 0;
    int clock2 = 0;
    int clock3 = 0;
    int clock4 = 0;

    sf::Sprite time1(digits);
    sf::Sprite time2(digits);
    sf::Sprite time3(digits);
    sf::Sprite time4(digits);

    time1.setPosition((numCols*32)-97, 32*(numRows+0.5f)+16);
    time2.setPosition((numCols*32)-97 + 21, 32*(numRows+0.5f)+16);
    time3.setPosition((numCols*32)-54, 32*(numRows+0.5f)+16);
    time4.setPosition((numCols*32)-54 + 21, 32*(numRows+0.5f)+16);

    bool Paused = false;
    int timeelapsed = 0;
    int windowtime = 0;


   auto starttime = chrono::high_resolution_clock ::now();
   auto pausetime = chrono::high_resolution_clock ::now();


    sf::Sprite touch;
    touch.setTexture(pause);
    touch.setPosition(plays.getPosition());

    sf::Sprite restartbutton;
    restartbutton.setTexture(happy);
    restartbutton.setPosition(happys.getPosition());
    int numofwins = 0;

    while (newWindow.isOpen()) {
        sf::Event event;

        while (newWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                newWindow.close();
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right &&
                !game_over) {
                int rv = event.mouseButton.y / 32;
                int cv = event.mouseButton.x / 32;
                if (tiles[rv][cv].isFlagged && !Paused && !game_over && !game_win) {
                    tiles[rv][cv].removeFlag(nummineholder);
                }else if(!Paused && !game_over && !game_win) {
                    tiles[rv][cv].placeFlag(nummineholder);
                }
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                int rv = event.mouseButton.y / 32;
                int cv = event.mouseButton.x / 32;
                if (rv >= 0 && rv < numRows && cv >= 0 && cv < numCols && !game_over && !game_win) {
                    if (tiles[rv][cv].isMine && !Paused && !tiles[rv][cv].isFlagged) {
                        for (unsigned int i = 0; i < numRows; i++) {
                            for (unsigned int j = 0; j < numCols; j++) {
                                if(tiles[i][j].isMine && !tiles[i][j].isFlagged){
                                    tiles[i][j].Draw_Mine(newWindow,mineSprite,revealed);
                                }
                            }
                        }
                        game_over = true;
                    }
                    else if(!Paused){
                        Reveal_Tiles(tiles[rv][cv],revealtiles);
                        game_win = if_won(tiles,numRows,numCols);
                        if(game_win){
                            numofwins++;
                            nummineholder = 0;
                        }

                    }

                }
                sf::FloatRect pausearea = touch.getGlobalBounds();
                sf::FloatRect debugarea = debugs.getGlobalBounds();
                sf::FloatRect leaderboardarea = boards.getGlobalBounds();
                sf::FloatRect Happyarea = restartbutton.getGlobalBounds();

                if (pausearea.contains(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)) && !game_over && !game_win) {
                    if (Paused == true) {
                        Paused = false;
                        touch.setTexture(pause);
                        auto resumetime = chrono::high_resolution_clock ::now();
                        auto timepassing = chrono::duration_cast<chrono::seconds>(resumetime - pausetime);
                        timeelapsed += timepassing.count();
                    } else {
                        Paused = true;
                        touch.setTexture(play);
                        pausetime = chrono::high_resolution_clock :: now();

                    }
                }
                if (debugarea.contains(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))&& !game_over && !game_win &&!Paused) {
                    if (debugging == true) {
                        debugging = false;
                    } else {
                        debugging = true;
                    }
                }
                if (leaderboardarea.contains(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                    if (!Paused){
                        Paused = true;
                        ifboardopen = true;
                        pausetime = chrono::high_resolution_clock :: now();

                        for(int i = 0; i < numRows; i++){
                            for(int j = 0; j < numCols; j++){
                                tiles[i][j].drawnothing(newWindow, revealed);
                            }
                        }
                        newWindow.display();

                        sf::RenderWindow window3(sf::VideoMode(width2, height2), "Leaderboard");
                        while (window3.isOpen()) {
                            sf::Event event2;
                            while (window3.pollEvent(event2)) {
                                if (event2.type == sf::Event::Closed) {
                                    window3.close();
                                    auto resume = chrono::high_resolution_clock ::now();
                                    for(int i = 0; i < numRows; i++){
                                        for(int j = 0; j < numCols; j++){


                                            if (!tiles[i][j].isRevealed) {
                                            }
                                        }

                                    }


                                    auto time_elapsed = duration_cast<chrono::seconds>(resume - pausetime);
                                    timeelapsed += time_elapsed.count();
                                    Paused = false;
                                    ifboardopen = false;
                                }
                            }

                            window3.clear(sf::Color::Blue);
                            window3.draw(text4);

                            if (!game_win)window3.draw(textstart);
                            if(game_win){
                                fstream leaderboardFile("files/leaderboard.txt");
                                string line;
                                vector <string> textinsidef;
                                vector <string> linesbefore;
                                while(getline( leaderboardFile,line)){
                                    linesbefore.push_back(string(line));
                                    string token;
                                    int pos = 0;
                                    while((pos = line.find(',')) != string::npos){
                                        token = line.substr(0, pos);
                                        textinsidef.push_back(token);
                                        line.erase(0, pos+1);
                                    }
                                    textinsidef.push_back(line);
                                }

                                string t2 = "1.\t" + textinsidef[0] + "\t"+ textinsidef[1] + "\n\n" + "2.\t" + textinsidef[2] + "\t"+ textinsidef[3]+ "\n\n" + "3.\t" + textinsidef[4] + "\t"+ textinsidef[5]+ "\n\n" + "4.\t" + textinsidef[6] + "\t"+ textinsidef[7]+ "\n\n" + "5.\t" + textinsidef[8] + "\t"+ textinsidef[9]+ "\n\n";
                                sf::Text textL2(t2, font, 18);
                                setText(textL2, width2/2.0f, height2/2.0f + 20);
                                text4.setStyle(sf::Text::Bold);
                                window3.draw(textL2);
                            }
                            window3.display();
                            ifboardopen = true;
                            Paused = true;
                        }
                        Paused = false;
                        ifboardopen = false;

                    }
                    for (int i = 0; i < numRows; i++){
                        for (int j = 0; j < numCols; j++){
                            tiles[i][j].drawnothing(newWindow, revealed);

                        }
                    }
                }
                if (Happyarea.contains(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        game_over = false;
                        ifboardopen = false;
                        game_win = false;
                        debugging = false;
                        revealtiles = 0;
                        starttime = chrono::high_resolution_clock ::now();
                        pausetime = chrono::high_resolution_clock ::now();
                        digit(newWindow, time1, 0);
                        digit(newWindow, time2, 0);
                        digit(newWindow, time3, 0);
                        digit(newWindow, time4, 0);
                        tiles.clear();
                        nummineholder = numMines;
                        tiles.resize(numRows, vector<Tile>(numCols));
                        for (unsigned int i = 0; i < numRows; ++i) {
                            for (unsigned int j = 0; j < numCols; ++j) {
                                Tile &tile = tiles[i][j];
                                tile.position = sf::Vector2f(j, i);
                                tile.initializeTile(numRows,numCols);
                                tile.sprite.setPosition(j * 32, i * 32);
                            }
                        }
                    tiles[0][0].placeMines(tiles, numMines);
                        nummineholder = numMines;
                        Paused = false;
                        touch.setTexture(pause);
                        numofwins = 0;
                }
                restartbutton.setTexture(happy);
            }
        }

        newWindow.clear(sf::Color::White);

        int fmine = numMines / 10;
        int smine = numMines % 10;
        int tmine = 0;

        sf::Sprite count1(digits);
        sf::Sprite count2(digits);
        sf::Sprite count3(digits);

        count1.setPosition(12, 32 * (numRows+0.5f)+16);
        count2.setPosition(33, 32 * (numRows+0.5f)+16);
        count3.setPosition(33 + 21, 32 * (numRows+0.5f)+16);

        for (unsigned int i = 0; i < numRows; ++i) {
            for (unsigned int j = 0; j < numCols; ++j) {
                if (debugging) {
                    if(Paused){
                        for(int i = 0; i < numRows; i++){
                            for(int j = 0; j < numCols; j++){
                                tiles[i][j].drawnothing(newWindow,revealed);
                            }
                        }
                    }
                    else if (tiles[i][j].isMine) {
                        tiles[i][j].Draw_Mine(newWindow, mineSprite, revealed);
                    }
                    else if (tiles[i][j].isFlagged){
                        tiles[i][j].draw(newWindow);
                    }
                    else if(!tiles[i][j].isMine){
                        if(tiles[i][j].isRevealed){
                            if(tiles[i][j].adjacentMines == 0){
                                tiles[i][j].drawnothing(newWindow,revealed);
                            }
                            else if(tiles[i][j].adjacentMines == 1){
                                tiles[i][j].drawRevealedTile(newWindow,number1 ,revealed, tiles[i][j]);
                            }
                            else if(tiles[i][j].adjacentMines == 2){
                                tiles[i][j].drawRevealedTile(newWindow,number2 ,revealed, tiles[i][j]);
                            }
                            else if(tiles[i][j].adjacentMines == 3){
                                tiles[i][j].drawRevealedTile(newWindow,number3 ,revealed, tiles[i][j]);
                            }
                            else if(tiles[i][j].adjacentMines == 4){
                                tiles[i][j].drawRevealedTile(newWindow,number4 ,revealed, tiles[i][j]);
                            }
                            else if(tiles[i][j].adjacentMines == 5){
                                tiles[i][j].drawRevealedTile(newWindow,number5 ,revealed, tiles[i][j]);
                            }
                            else if(tiles[i][j].adjacentMines == 6){
                                tiles[i][j].drawRevealedTile(newWindow,number6 ,revealed, tiles[i][j]);
                            }
                            else if(tiles[i][j].adjacentMines == 7){
                                tiles[i][j].drawRevealedTile(newWindow,number7 ,revealed, tiles[i][j]);
                            }
                            else if(tiles[i][j].adjacentMines == 8){
                                tiles[i][j].drawRevealedTile(newWindow,number8 ,revealed, tiles[i][j]);
                            }
                        }
                        else{
                            tiles[i][j].draw(newWindow);
                            tiles[i][j].drawNumberSprites(newWindow);
                        }
                    }
                }
                if(!debugging){
                    if(tiles[i][j].isRevealed){
                        if(tiles[i][j].adjacentMines == 0){
                            tiles[i][j].drawnothing(newWindow,revealed);
                        }
                        else if(tiles[i][j].adjacentMines == 1){
                            tiles[i][j].drawRevealedTile(newWindow,number1 ,revealed, tiles[i][j]);
                        }
                        else if(tiles[i][j].adjacentMines == 2){
                            tiles[i][j].drawRevealedTile(newWindow,number2 ,revealed, tiles[i][j]);
                        }
                        else if(tiles[i][j].adjacentMines == 3){
                            tiles[i][j].drawRevealedTile(newWindow,number3 ,revealed, tiles[i][j]);
                        }
                        else if(tiles[i][j].adjacentMines == 4){
                            tiles[i][j].drawRevealedTile(newWindow,number4 ,revealed, tiles[i][j]);
                        }
                        else if(tiles[i][j].adjacentMines == 5){
                            tiles[i][j].drawRevealedTile(newWindow,number5 ,revealed, tiles[i][j]);
                        }
                        else if(tiles[i][j].adjacentMines == 6){
                            tiles[i][j].drawRevealedTile(newWindow,number6 ,revealed, tiles[i][j]);
                        }
                        else if(tiles[i][j].adjacentMines == 7){
                            tiles[i][j].drawRevealedTile(newWindow,number7 ,revealed, tiles[i][j]);
                        }
                        else if(tiles[i][j].adjacentMines == 8){
                            tiles[i][j].drawRevealedTile(newWindow,number8 ,revealed, tiles[i][j]);
                        }
                    }
                    else if(tiles[i][j].isMine && game_over){
                        tiles[i][j].Draw_Mine(newWindow,mineSprite,revealed);
                    }
                    else{
                    tiles[i][j].draw(newWindow);
                    tiles[i][j].drawNumberSprites(newWindow);
                    }
                    if(Paused){
                        for(int i = 0; i < numRows; i++){
                            for(int j = 0; j < numCols; j++){
                                tiles[i][j].drawnothing(newWindow,revealed);
                            }
                        }
                    }
                }
            }
        }

        fmine = abs(nummineholder) / 10;
        smine = abs(nummineholder) % 10;
        if (nummineholder < 0){tmine = 10;}
        else{tmine = 0;}

        if(!Paused && !game_over && !game_win){
            auto ending = chrono::high_resolution_clock::now();
            auto elapsed = chrono::duration_cast<chrono::seconds>(ending - starttime).count();
            elapsed = elapsed - timeelapsed;
            num_1 = (elapsed / 60) / 10;
            num_2 = (elapsed / 60) % 10;
            num_3 = (elapsed % 60) / 10;
            num_4 = (elapsed % 60) % 10;
        }
        digit(newWindow, count2, fmine);
        digit(newWindow, count3, smine);
        digit(newWindow, count1, tmine);

        digit(newWindow, time1, num_1);
        digit(newWindow, time2, num_2);
        digit(newWindow, time3, num_3);
        digit(newWindow, time4, num_4);

    if(game_over){
        restartbutton.setTexture(sad);
    }else if(game_win){
        restartbutton.setTexture(happywin);
        for (unsigned int i = 0; i < numRows; ++i) {
            for (unsigned int j = 0; j < numCols; ++j) {
            if(tiles[i][j].isMine){
                Flag2.setPosition(tiles[i][j].position);
                newWindow.draw(Flag2);
               }
            }
        }
        string name = playerName;
    }
    newWindow.draw(restartbutton);
    newWindow.draw(debugs);
    newWindow.draw(boards);
    newWindow.draw(touch);
    newWindow.display();

}


return 0;
}




