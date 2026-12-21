#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <cstdlib>
#include <ctime>
using namespace sf;
using namespace std;
void running_right(Sprite& PlayerSprite, Texture& run1, Texture& run2, Texture& run3, Clock& runningClock, int& runningFrame,int& PlayerSpriteHeight){
	// Changing frames for right based on 0.12 sec, setting proportions using IntRect(Left, top, width, height)
  	if (runningClock.getElapsedTime().asSeconds() >= 0.12){
      runningFrame++;
      	if (runningFrame > 2)
          runningFrame = 0;
    	runningClock.restart();}
  	if (runningFrame == 0){
		PlayerSpriteHeight = 45;
		PlayerSprite.setTexture(run1);
    	PlayerSprite.setTextureRect(IntRect(0, 0, 40, 54));}
  	else if (runningFrame == 1){
		PlayerSpriteHeight = 42;
		PlayerSprite.setTexture(run2);
		PlayerSprite.setTextureRect(IntRect(0, 0, 27, 51));}
  	else if (runningFrame == 2){
		PlayerSpriteHeight = 49;
    	PlayerSprite.setTexture(run3);
    	PlayerSprite.setTextureRect(IntRect(0, 0, 28, 58));}
		PlayerSprite.setScale(3, 2.8);
}

void running_left(Sprite& PlayerSprite, Texture& runleft1, Texture& runleft2, Texture& runleft3, Clock& runningClock, int& runningFrame,int& PlayerSpriteHeight){
  	// Changing frames for left based on 0.12 sec, setting proportions using IntRect(Left, top, width, height)
  	if (runningClock.getElapsedTime().asSeconds() >= 0.12){
      	runningFrame++;
      	if (runningFrame > 2)
          	runningFrame = 0;
    	runningClock.restart();
  	}
  	if (runningFrame == 0){
		PlayerSpriteHeight = 45;
      	PlayerSprite.setTexture(runleft1);
      	PlayerSprite.setTextureRect(IntRect(0, 0, 40, 54));}
  	else if (runningFrame == 1){
	  	PlayerSpriteHeight = 42;
      	PlayerSprite.setTexture(runleft2);
      	PlayerSprite.setTextureRect(IntRect(0, 0, 27, 51));}
  	else if (runningFrame == 2){
		PlayerSpriteHeight = 49;
      	PlayerSprite.setTexture(runleft3);
      	PlayerSprite.setTextureRect(IntRect(0, 0, 28, 58));}
  	PlayerSprite.setScale(3, 2.8);
}

void crouch_run_right(Sprite& PlayerSprite,Texture& crouch1, Texture& crouch2,Texture& crouch3, Texture& crouch4,Clock& crouchClock, int& crouchFrame, int& PlayerSpriteHeight){
  	// Changing frames for crouching based on 0.12 sec, setting proportions using IntRect(Left, top, width, height)
  	if (crouchClock.getElapsedTime().asSeconds() >= 0.12){
      	crouchFrame++;
      	if (crouchFrame > 3)
          	crouchFrame = 0;
      	crouchClock.restart();
  	}
  	if (crouchFrame == 0){
      	PlayerSprite.setTexture(crouch1, true);
      	PlayerSpriteHeight = 27;}
  	else if (crouchFrame == 1){
      	PlayerSprite.setTexture(crouch2, true);
      	PlayerSpriteHeight = 28;}
  	else if (crouchFrame == 2){
      	PlayerSprite.setTexture(crouch3, true);
      	PlayerSpriteHeight = 28;}
  	else if (crouchFrame == 3){
      	PlayerSprite.setTexture(crouch4, true);
      	PlayerSpriteHeight = 28;}
  	PlayerSprite.setScale(3, 2.8);
}
void crouch_run_left(Sprite& PlayerSprite,Texture& crouch1, Texture& crouch2,Texture& crouch3, Texture& crouch4, Clock& crouchClock, int& crouchFrame, int&PlayerSpriteHeight){
  if (crouchClock.getElapsedTime().asSeconds() >= 0.12){
      crouchFrame++;
      if (crouchFrame > 3)
          crouchFrame = 0;
      crouchClock.restart();
  }
  if (crouchFrame == 0){
  PlayerSprite.setTexture(crouch1, true);
  PlayerSpriteHeight = 27;
}
else if (crouchFrame == 1){
  PlayerSprite.setTexture(crouch2, true);
  PlayerSpriteHeight = 28;
}
else if (crouchFrame == 2){
  PlayerSprite.setTexture(crouch3, true);
  PlayerSpriteHeight = 28;
}
else if (crouchFrame == 3){
  PlayerSprite.setTexture(crouch4, true);
  PlayerSpriteHeight = 28;
}
  PlayerSprite.setScale(3, 2.8);
}

bool isSolidTile(char tile);
bool isPlatformTile(char tile);
//Enemies
void crawler(char** lvl,float& crawler_x, float& crawler_y, float& crawlerspeed,int crawlerwidth,int crawlerheight,const int sizeofmapcell,const int mapheight,const int mapwidth,Sprite& crawlerSprite,Texture& crawler1,Texture& crawlerdown,Clock& crawlerTime,int& crawlerAnimationFrame,int screen_x){
  if (crawlerTime.getElapsedTime().asSeconds() >= 0.12){
      crawlerAnimationFrame++;
      if (crawlerAnimationFrame >1)
          crawlerAnimationFrame = 0;
      crawlerTime.restart();
  }
  if(crawlerAnimationFrame == 0){
      crawlerSprite.setTexture(crawler1, true);
  }
  else{
      crawlerSprite.setTexture(crawlerdown, true);
    
}
float nextxmovement = crawler_x + crawlerspeed;//horizontal movement
if (nextxmovement < 0 || nextxmovement + crawlerwidth > screen_x){
  crawlerspeed = -crawlerspeed;
  nextxmovement = crawler_x + crawlerspeed;
}
int crawlerrow=(int)(crawler_y + crawlerheight/2) / sizeofmapcell;
int crawlerfeetrow=(int)(crawler_y + crawlerheight+5) / sizeofmapcell;
int frontcolumn=0;
if(crawlerspeed > 0){
  frontcolumn=(int)(nextxmovement + crawlerwidth) / sizeofmapcell;
}
else{
  frontcolumn=(int)(nextxmovement) / sizeofmapcell;
}
if (frontcolumn < 0 || frontcolumn >= mapwidth){
  crawlerspeed = -crawlerspeed;
  nextxmovement = crawler_x + crawlerspeed;
  if (crawlerspeed > 0){
      frontcolumn = (int)(nextxmovement + crawlerwidth) / sizeofmapcell;
  }
  else{
      frontcolumn = (int)(nextxmovement) / sizeofmapcell;
  }
}
if(crawlerrow >= 0 && crawlerrow < mapheight && crawlerfeetrow>=0 && crawlerfeetrow < mapheight && frontcolumn >= 0 && frontcolumn < mapwidth){
  char crawlerlevel=lvl[crawlerrow][frontcolumn];
  char crawlerfeetlevel=lvl[crawlerfeetrow][frontcolumn];
 bool crawlercollide = isSolidTile(crawlerlevel);
bool crawlerfeetcollide = !isPlatformTile(crawlerfeetlevel);
  if(crawlercollide || crawlerfeetcollide){
crawlerspeed = -crawlerspeed;
  }
  else{
      crawler_x = nextxmovement;
  }
}
  if(crawlerspeed > 0){
      crawlerSprite.setScale(3, 2.8);
      crawlerSprite.setPosition(crawler_x,crawler_y);
  }
  else{
      crawlerSprite.setScale(-3, 2.8);
      crawlerSprite.setPosition(crawler_x + crawlerwidth, crawler_y);
  }
}

bool iscollisionhappen(float player_x,float player_y,int playerwidth,int playerheight,float enemy_x,float enemy_y,int enemywidth,int enemyheight){
    if(player_x + playerwidth < enemy_x || player_x > enemy_x + enemywidth || player_y + playerheight < enemy_y || player_y > enemy_y + enemyheight){
        return false;
    }
    else{
        return true;
    }
}

void shootBullet(Sprite& bulletSprite, bool& bulletActive,float& bullet_x, float& bullet_y,int& bulletDirection, int& bulletScreen,float player_x, float player_y, int PlayerWidth,int PlayerHeight, int direction, int currentScreen){
    bulletActive = true;
    bulletSprite.setScale(3, 2.8);
    bulletDirection = direction;
    bulletScreen = currentScreen;
    //shoots from half the height  of quinn
    bullet_y = player_y + PlayerHeight / 2;
    if (direction == 1){
        bullet_x = player_x + PlayerWidth;
    }
    else{
        //gets out from the front of quins body
        bullet_x = player_x - bulletSprite.getGlobalBounds().width;
    }
    bulletSprite.setPosition(bullet_x, bullet_y);
}


void updateBullet(Sprite& bulletSprite, bool& bulletActive,float& bullet_x, float bullet_y, int bulletDirection,int screen_x){
    if (bulletActive){
        //bullets horizontal movement/speed
        bullet_x += bulletDirection * 15;
        bulletSprite.setPosition(bullet_x, bullet_y);

        if (bullet_x < 0 || bullet_x > screen_x){
            bulletActive = false;
        }
    }
}

void throwGrenade(Sprite& grenadeSprite, Texture& grenadeProjectile1, bool& grenadeProjectileActive, bool& grenadeExploding,float& grenade_x, float& grenade_y,float& grenade_velocityX, float& grenade_velocityY,int& grenadeDirection, int& grenadeScreen,float player_x, float player_y, int PlayerWidth,int PlayerHeight, int direction, int currentScreen){
    grenadeProjectileActive = true;
    grenadeExploding = false;
    grenadeSprite.setTexture(grenadeProjectile1, true);
    grenadeDirection = direction;
    grenadeScreen = currentScreen;
    grenadeSprite.setScale(3, 2.8);
    //how much it goes forward//and how much it goes down
    grenade_velocityX = direction * 9;
    grenade_velocityY = -13;
    grenade_y = player_y + PlayerHeight / 2;
    if (direction == 1) {
        grenade_x = player_x + PlayerWidth;
    }
    else{
        //gets original image height/width
        grenade_x = player_x - grenadeSprite.getGlobalBounds().width;
    }
    grenadeSprite.setPosition(grenade_x, grenade_y);
}

void updateGrenade(Sprite& grenadeSprite, bool& grenadeProjectileActive, bool& grenadeExploding, float& grenade_x, float& grenade_y,float& grenade_velocityX, float& grenade_velocityY,Clock& grenadeExplosionClock,int screen_y, int screen_x){
    if (grenadeProjectileActive){
        if (grenadeExploding){
            if (grenadeExplosionClock.getElapsedTime().asSeconds() >= 0.4f){
                grenadeProjectileActive = false;
                grenadeExploding = false;
            }
        }
        else{
            //distance/time+the curent position of the grenade=so we get the knew psoition of the grenade
            grenade_x += grenade_velocityX;
            grenade_y += grenade_velocityY;
            //trajectory/curvepath of the grenade
            grenade_velocityY += 0.5f;
            grenadeSprite.setPosition(grenade_x, grenade_y);
            if (grenade_x < 0 || grenade_x > screen_x ||grenade_y > screen_y){
                grenadeProjectileActive = false;
            }
        }
    }
}

bool isSolidTile(char tile)
{
    return tile == 'H' || tile == 'V' || tile == 'Y' || tile == 'C' ||
           tile == 'A' || tile == 'B' || tile == 'D' || tile == 'E' ||
           tile == 'G' || tile == 'N' || tile == 'R';
}

bool isLadderTile(char tile)
{
    return tile == 'L' || tile == 'F' || tile == 'P';
}


bool isPlatformTile(char tile)
{
    return isSolidTile(tile);
}

//finds longest platform for crawler
bool findCrawlerPlatform(char** lvl, int mapheight, int mapwidth,int cell_size, int crawlerwidth, int crawlerheight, float& crawler_x, float& crawler_y)
{
    int bestRow = -1;
    int bestStart = -1;
    int bestLength = 0;
    for (int row = 0; row < mapheight; row++)
    {
        int col = 0;
        while (col < mapwidth)
        {
            if (isPlatformTile(lvl[row][col]))
            {
                int start = col;
                int length = 0;
                while (col < mapwidth && isPlatformTile(lvl[row][col]))
                {
                    length++;
                    col++;
                }
                if (length > bestLength)
                {
                    bestLength = length;
                    bestRow = row;
                    bestStart = start;
                }
            }
            else
            {
                col++;
            }
        }
    }
    if (bestRow == -1 || bestLength * cell_size < crawlerwidth + cell_size)
    {
        return false;
    }

    int crawlerTiles = (crawlerwidth + cell_size - 1) / cell_size;
    int startColumn = bestStart + (bestLength - crawlerTiles) / 2;
    crawler_x = startColumn * cell_size;
    crawler_y = bestRow * cell_size - crawlerheight;
    return true;
}

void blue_enemy_gravity(char** lvl, float& enemy_y, float& velocityY, bool& enemyOnGround, float gravity, float terminal_Velocity, float& enemy_x, int enemyWidth, int enemyHeight, int cell_size, int height, int width, Sprite& enemySprite, Texture& enemy1, Texture& enemy2)
{//enemies next vertical position+enemy height is added 
    float next_y = enemy_y + velocityY;
    //convert pixel position into a map row
    int row = (int)(next_y + enemyHeight) / cell_size;
    int left_col = (int)enemy_x / cell_size;
    int right_col = (int)(enemy_x + enemyWidth) / cell_size;
    int mid_col = (int)(enemy_x + enemyWidth / 2) / cell_size;
    bool groundFound = false;
    if (row >= 0 && row < height)
    {
        if (left_col >= 0 && left_col < width && isSolidTile(lvl[row][left_col]))
        {
            groundFound = true;
        }
        if (right_col >= 0 && right_col < width && isSolidTile(lvl[row][right_col]))
        {
            groundFound = true;
        }
        if (mid_col >= 0 && mid_col < width && isSolidTile(lvl[row][mid_col]))
        {
            groundFound = true;
        }
    }
    if (groundFound && velocityY >= 0)
    {
        enemy_y = row * cell_size - enemyHeight;
        velocityY = -15;
        enemyOnGround = true;
    }
    else
    {
        enemy_y = next_y;
        enemyOnGround = false;
        velocityY += gravity;
        if (velocityY >= terminal_Velocity)
            velocityY = terminal_Velocity;
    }
    if (enemyOnGround)
        enemySprite.setTexture(enemy1);
    else
        enemySprite.setTexture(enemy2);
        enemySprite.setPosition(enemy_x, enemy_y);
}


  void blue_enemy_move(float& enemy_x, float player_x, float enemy_speed){
      if (enemy_x < player_x){
          enemy_x = enemy_x + enemy_speed;
      }
      else if (enemy_x > player_x){
          enemy_x = enemy_x - enemy_speed;
      }
}


//flying insect
void flying_insect(float& insect_x, float& insect_y,float insect_start_x, float insect_end_x,  float insect_base_y, float& insect_hover_offset, int& insect_hover_dir, float& insect_speed, int insect_width, int insect_height,
Sprite& insectSprite, Texture& insect1, Texture& insect2,Clock& insectClock, int& insectAnimFrame){
if (insectClock.getElapsedTime().asSeconds() >= 0.12f){
insectAnimFrame++;
if (insectAnimFrame > 1){
insectAnimFrame = 0;
}
insectClock.restart();
}
if (insectAnimFrame == 0){
insectSprite.setTexture(insect1, true);
}
else{
insectSprite.setTexture(insect2, true);
}
//Horizontal movement
insect_x += insect_speed;
if (insect_x >= insect_end_x){
insect_x = insect_end_x;
insect_speed = -insect_speed;
}
else if (insect_x <= insect_start_x){
insect_x = insect_start_x;
insect_speed = -insect_speed;
}
// Vertical movement
insect_hover_offset += 0.8f * insect_hover_dir;
if (insect_hover_offset >= 16.0f){
insect_hover_dir = -1;
}
else if (insect_hover_offset <= -16.0f){
insect_hover_dir = 1;
}
insect_y = insect_base_y + insect_hover_offset;
// 4. Flip sprite left/right using your exact crawler scale/position style
if (insect_speed > 0){
insectSprite.setScale(3.0f, 2.8f);
insectSprite.setPosition(insect_x, insect_y);
}
else{
insectSprite.setScale(-3.0f, 2.8f);
insectSprite.setPosition(insect_x + insect_width, insect_y);
}
}
//Weapons 1/2/3:Laser/Gun/Grenade
void laser_whip(Sprite& PlayerSprite, Texture& slash1, Texture& slash2,  Texture& slash3, Texture& slash4,  Texture& slash5, Texture& slashl1, Texture& slashl2,Texture& slashl3, Texture& slashl4,Texture& slashl5,Clock& attackClock, int& attackFrame,int attackDirection, int& PlayerSpriteHeight,bool& attacking){
  if (attackClock.getElapsedTime().asSeconds() >= 0.10){
      attackFrame++;
      attackClock.restart();
      if (attackFrame >= 5){
          attacking = false;
          attackFrame = 0;
          return;
      }
  }
  if (attackDirection == 1){
      if (attackFrame == 0){
          PlayerSprite.setTexture(slash1, true);
          PlayerSpriteHeight = slash1.getSize().y;
      }
      else if (attackFrame == 1){
          PlayerSprite.setTexture(slash2, true);
          PlayerSpriteHeight = slash2.getSize().y;
      }
      else if (attackFrame == 2){
          PlayerSprite.setTexture(slash3, true);
          PlayerSpriteHeight = slash3.getSize().y;
      }
      else if (attackFrame == 3){
          PlayerSprite.setTexture(slash4, true);
          PlayerSpriteHeight = slash4.getSize().y;
      }
      else if (attackFrame == 4){
          PlayerSprite.setTexture(slash5, true);
          PlayerSpriteHeight = slash5.getSize().y;
      }
  }
  else{
      if (attackFrame == 0){
          PlayerSprite.setTexture(slashl1, true);
          PlayerSpriteHeight = slashl1.getSize().y;
      }
      else if (attackFrame == 1){
          PlayerSprite.setTexture(slashl2, true);
          PlayerSpriteHeight = slashl2.getSize().y;
      }
      else if (attackFrame == 2){
          PlayerSprite.setTexture(slashl3, true);
          PlayerSpriteHeight = slashl3.getSize().y;
      }
      else if (attackFrame == 3){
          PlayerSprite.setTexture(slashl4, true);
          PlayerSpriteHeight = slashl4.getSize().y;
      }
      else if (attackFrame == 4){
          PlayerSprite.setTexture(slashl5, true);
          PlayerSpriteHeight = slashl5.getSize().y;
      }
  }
  PlayerSprite.setScale(3, 2.8);
}

void animate_player(Sprite& PlayerSprite, int row, int totalFrames,int frameWidth, int frameHeight, float deltaTime,float& animationTimer, int& currentFrame, int& previousRow){
if (row != previousRow){
currentFrame = 0;
animationTimer = 0;
previousRow = row;
}
animationTimer += deltaTime;
if (animationTimer >= 0.15){
currentFrame++;
if (currentFrame >= totalFrames)
currentFrame = 0;
animationTimer = 0;
}
PlayerSprite.setTextureRect(IntRect(
currentFrame * frameWidth,
row * frameHeight,
frameWidth,
frameHeight));
}

void loadLevel(const char* filename, char*** screens, int numScreens, int height, int width){
  ifstream file(filename);
  char ch;
  for (int s = 0; s < numScreens; s += 1){
      for (int i = 0; i < height; i += 1){
          for (int j = 0; j < width; j += 1){
              file.get(ch);
              while (ch == '\n' || ch == '\r'){
                  file.get(ch);
              }
              screens[s][i][j] = ch;
          }
      }
  }
  file.close();
}

void display_level(RenderWindow& window, char** lvl, Texture& bgTex, Sprite& bgSprite,
    Texture& blockTexture, Sprite& blockSprite,
    Texture& blockTexture2, Sprite& blockSprite2,
    Texture& yellowTexture, Sprite& yellowSprite,
    Texture& crackTexture, Sprite& crackSprite,
    Texture& shadowTexture, Sprite& shadowSprite,
    Texture& ladderTexture, Sprite& ladderSprite,
    Texture& bgTex2, Sprite& bgSprite2,
    Texture& netblockTexture, Sprite& netblockSprite,
    Texture& greyladderTexture, Sprite& greyladderSprite,
    Texture& greyHTexture, Sprite& greyHSprite,
    Texture& greyVTexture, Sprite& greyVSprite,
    Texture& pinkblockTexture, Sprite& pinkblockSprite,
    Texture& bgL3_1, Sprite& bgL3Sprite1,
    Texture& bgL3_2, Sprite& bgL3Sprite2,
    Texture& L3walkerTexture, Sprite& L3walkerSprite,
    Texture& L3fillTexture, Sprite& L3fillSprite,
    Texture& L3smallTexture, Sprite& L3smallSprite,
    Texture& waterTexture, Sprite& waterSprite,
    Texture& secondfillerTexture, Sprite& secondfillerSprite,
    Texture& secondwalkerTexture, Sprite& secondwalkerSprite,
    Texture& grassTexture, Sprite& grassSprite,
    Texture& lastladderTexture, Sprite& lastladderSprite,
    Texture& vinesTexture, Sprite& vinesSprite,
    Texture& bluewalkerTexture, Sprite& bluewalkerSprite,
    Texture& bluefillerTexture, Sprite& bluefillerSprite,
    int currentLevel, int currentScreen,
    const int height, const int width, const int cell_size)
{
    // BACKGROUNDS
    if (currentLevel == 1)
        window.draw(bgSprite);
    else if (currentLevel == 2)
        window.draw(bgSprite2);
    else if (currentLevel == 3)
    {
        if (currentScreen == 0 || currentScreen == 1)
            window.draw(bgL3Sprite1);
        else
            window.draw(bgL3Sprite2);
    }
    // BLOCKS
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float x = j * cell_size;
            float y = i * cell_size;
            // LEVEL 1
            if (currentLevel == 1)
            {
                if (lvl[i][j] == 'V')
                {
                    blockSprite.setPosition(x, y);
                    window.draw(blockSprite);
                }
                else if (lvl[i][j] == 'H')
                {
                    blockSprite2.setPosition(x, y);
                    window.draw(blockSprite2);
                }
                else if (lvl[i][j] == 'Y')
                {
                    yellowSprite.setPosition(x, y);
                    window.draw(yellowSprite);
                }
                else if (lvl[i][j] == 'C')
                {
                    crackSprite.setPosition(x, y);
                    window.draw(crackSprite);
                }
                else if (lvl[i][j] == 'S')
                {
                    shadowSprite.setPosition(x, y);
                    window.draw(shadowSprite);
                }
                else if (lvl[i][j] == 'L')
                {
                    ladderSprite.setPosition(x, y);
                    window.draw(ladderSprite);
                }
            }
            // LEVEL 2
            else if (currentLevel == 2)
            {
                if (lvl[i][j] == 'A') // Grey horizontal
                {
                    greyHSprite.setPosition(x, y);
                    window.draw(greyHSprite);
                }
                else if (lvl[i][j] == 'B') // Grey vertical
                {
                    greyVSprite.setPosition(x, y);
                    window.draw(greyVSprite);
                }
                else if (lvl[i][j] == 'D') // Pink
                {
                    pinkblockSprite.setPosition(x, y);
                    window.draw(pinkblockSprite);
                }
                else if (lvl[i][j] == 'E') // Net
                {
                    netblockSprite.setPosition(x, y);
                    window.draw(netblockSprite);
                }
                else if (lvl[i][j] == 'F') // Grey ladder
                {
                    greyladderSprite.setPosition(x, y);
                    window.draw(greyladderSprite);
                }
            }
            // LEVEL 3
            else if (currentLevel == 3)
            {
                if (currentScreen == 0 || currentScreen == 1)
                {
                    if (lvl[i][j] == 'G')
                    {
                        L3walkerSprite.setPosition(x, y);
                        window.draw(L3walkerSprite);
                    }
                    else if (lvl[i][j] == 'I')
                    {
                        L3fillSprite.setPosition(x, y);
                        window.draw(L3fillSprite);
                    }
                    else if (lvl[i][j] == 'J')
                    {
                        L3smallSprite.setPosition(x, y);
                        window.draw(L3smallSprite);
                    }
                    else if (lvl[i][j] == 'K')
                    {
                        waterSprite.setPosition(x, y);
                        window.draw(waterSprite);
                    }
                }
                else
                {
                    if (lvl[i][j] == 'M')
                    {
                        secondfillerSprite.setPosition(x, y);
                        window.draw(secondfillerSprite);
                    }
                    else if (lvl[i][j] == 'N')
                    {
                        secondwalkerSprite.setPosition(x, y);
                        window.draw(secondwalkerSprite);
                    }
                    else if (lvl[i][j] == 'O')
                    {
                        grassSprite.setPosition(x, y);
                        window.draw(grassSprite);
                    }
                    else if (lvl[i][j] == 'P')
                    {
                        lastladderSprite.setPosition(x, y);
                        window.draw(lastladderSprite);
                    }
                    else if (lvl[i][j] == 'Q')
                    {
                        vinesSprite.setPosition(x, y);
                        window.draw(vinesSprite);
                    }
                    else if (lvl[i][j] == 'R')
                    {
                        bluewalkerSprite.setPosition(x, y);
                        window.draw(bluewalkerSprite);
                    }
                    else if (lvl[i][j] == 'T')
                    {
                        bluefillerSprite.setPosition(x, y);
                        window.draw(bluefillerSprite);
                    }
                }
            }
        }
    }
}


void player_gravity(char** lvl, float& offset_y, float& velocityY, bool& onGround, const float& gravity, float& terminal_Velocity, float& player_x, float& player_y, const int cell_size, int& Pheight, int& Pwidth, const int height, const int width)
{
    offset_y = player_y + velocityY;
    int row = (int)(offset_y + Pheight) / cell_size;
    int left_col = (int)player_x / cell_size;
    int right_col = (int)(player_x + Pwidth) / cell_size;
    int mid_col = (int)(player_x + Pwidth / 2) / cell_size;
    bool groundFound = false;
    if (row >= 0 && row < height)
    {
        if (left_col >= 0 && left_col < width &&
            isSolidTile(lvl[row][left_col]))
        {
            groundFound = true;
        }
        if (mid_col >= 0 && mid_col < width &&
            isSolidTile(lvl[row][mid_col]))
        {
            groundFound = true;
        }
        if (right_col >= 0 && right_col < width &&
            isSolidTile(lvl[row][right_col]))
        {
            groundFound = true;
        }
    }
    if (groundFound && velocityY >= 0)
    {
        player_y = row * cell_size - Pheight;
        onGround = true;
    }
    else
    {
        player_y = offset_y;
        onGround = false;
    }
    if (!onGround)
    {
        velocityY += gravity;
        if (velocityY >= terminal_Velocity)
            velocityY = terminal_Velocity;
    }
    else
    {
        velocityY = 0;
    }
}

void moveright(float& player_x){
  player_x = player_x + 5;
}

void moveleft(float& player_x){
  player_x = player_x - 5;
}

void jump(float& velocityY, bool& onGround,bool& doubleJumpAvailable){
    if (onGround == true){
        //in sfml-upward movement is taken -ve/ foenward is taken -ve
        velocityY = -18;
        onGround = false;
    }
    else if (doubleJumpAvailable == true){
        velocityY = -18;
        doubleJumpAvailable = false;
    }
}

bool isOnLadder(char** lvl, float player_x, float player_y,
    int PlayerWidth, int PlayerHeight, int cell_size,
    int height, int width)
{
    int leftCol = (int)player_x / cell_size;
    int rightCol = (int)(player_x + PlayerWidth) / cell_size;
    int topRow = (int)player_y / cell_size;
    int bottomRow = (int)(player_y + PlayerHeight) / cell_size;
    for (int col = leftCol; col <= rightCol; col++)
    {
        for (int row = topRow; row <= bottomRow; row++)
        {
            if (col >= 0 && col < width &&
                row >= 0 && row < height)
            {
                if (isLadderTile(lvl[row][col]))
                {
                    return true;
                }
            }
        }
    }
    return false;
}


void HealthBar(Text& healthBar, float health){
   if (health > 10000)
       health = 10000;
   if (health < 0)
       health = 0;
   int lines = (int)(health / 50);
   char display[201];
   char* ptr = display;
   for (int i = 0; i < lines; i++){
       *ptr = '|';
       ptr++;
   }
   *ptr = '\0';
   healthBar.setString(display);
}


bool standingOnH(char** lvl, float enemy_x, float enemy_y, int enemyWidth, int enemyHeight, int cell_size, int height, int width)
{
    int row = (int)(enemy_y + enemyHeight) / cell_size;
    int left_col = (int)enemy_x / cell_size;
    int right_col = (int)(enemy_x + enemyWidth) / cell_size;
    if (row >= 0 && row < height)
    {
        for (int j = left_col; j <= right_col; j++)
        {
            if (j >= 0 && j < width &&
                isPlatformTile(lvl[row][j]))
            {
                return true;
            }
        }
    }
    return false;
}

bool aboveH(char** lvl, float enemy_x, float enemy_y,  int enemyWidth, int enemyHeight, int cell_size, int height, int width)
{
    int startRow = (int)(enemy_y + enemyHeight) / cell_size;
    int left_col = (int)enemy_x / cell_size;
    int right_col = (int)(enemy_x + enemyWidth) / cell_size;
    for (int j = left_col; j <= right_col; j++)
    {
        if (j >= 0 && j < width)
        {
            for (int i = startRow; i < height; i++)
            {
                if (isPlatformTile(lvl[i][j]))
                {
                    return true;
                }
            }
        }
    }
    return false;
}


bool findRandomPowerupPlatform(char** lvl, int height, int width, int cell_size, int powerupWidth, int powerupHeight, float& powerup_x, float& powerup_y)
{
    int validPlatforms = 0;
    // Count suitable platforms
    for (int i = 0; i < height; i++)
    {
        int j = 0;
        while (j < width)
        {
            if (isPlatformTile(lvl[i][j]))
            {
                int start = j;
                int length = 0;
                while (j < width && isPlatformTile(lvl[i][j]))
                {
                    length++;
                    j++;
                }
                if (length * cell_size >= powerupWidth)
                    validPlatforms++;
            }
            else
            {
                j++;
            }
        }
    }
    if (validPlatforms == 0)
        return false;
    int selectedPlatform = rand() % validPlatforms;
    //find the validity using the og size of power up
    for (int i = 0; i < height; i++)
    {
        int j = 0;
        while (j < width)
        {
            if (isPlatformTile(lvl[i][j]))
            {
                int start = j;
                int length = 0;
                while (j < width && isPlatformTile(lvl[i][j]))
                {
                    length++;
                    j++;
                }
                if (length * cell_size >= powerupWidth)
                {
                    if (selectedPlatform == 0)
                    {
                        int platformWidth = length * cell_size;
                        int availableSpace = platformWidth - powerupWidth;
                        powerup_x = start * cell_size + rand() % (availableSpace + 1);
                        powerup_y = i * cell_size - powerupHeight;
                        return true;
                    }
                    selectedPlatform--;
                }
            }
            else
            {
                j++;
            }
        }
    }
    return false;
}
void green_shooter( float shooter_x, float shooter_y,int shooterWidth, int shooterHeight, Sprite& shooterSprite,Texture& shooterLeft, Texture& shooterRight,Clock& shooterClock,bool& shootRight,Sprite& enemyBulletSprite,
Texture& bulletLeft, Texture& bulletRight,bool& enemyBulletActive,float& enemyBulletX, float& enemyBulletY,int& enemyBulletDirection,int screen_x){

    if (shootRight){
        shooterSprite.setTexture(shooterRight, true);}
    else{
        shooterSprite.setTexture(shooterLeft, true);
    }
    shooterSprite.setScale(0.25f, 0.25f);
    shooterSprite.setPosition(shooter_x, shooter_y);
    // alternating directions.
    if (shooterClock.getElapsedTime().asSeconds() >= 1.5f&& !enemyBulletActive){
        enemyBulletActive = true;
        enemyBulletSprite.setScale(0.25f,0.25f);
        if (shootRight){
            enemyBulletDirection = 1;
            enemyBulletSprite.setTexture(bulletRight, true);
            enemyBulletX = shooter_x + shooterWidth;}
        else{
            enemyBulletDirection = -1;
            enemyBulletSprite.setTexture(bulletLeft, true);
            enemyBulletX = shooter_x-enemyBulletSprite.getGlobalBounds().width;
        }
        enemyBulletY = shooter_y + shooterHeight / 2;
        enemyBulletSprite.setPosition(enemyBulletX, enemyBulletY);
        // Next time, face and shoot in the opposite direction.
        shootRight = !shootRight;
        shooterClock.restart();
    }
   //bullet movement
    if (enemyBulletActive){
        enemyBulletX += enemyBulletDirection * 10;
        enemyBulletSprite.setPosition(enemyBulletX, enemyBulletY);
        if (enemyBulletX < 0 || enemyBulletX > screen_x){
            enemyBulletActive = false;
        }
    }
}

bool findRandomLeopardPlatform(char** lvl, int height, int width, int cell_size, int leopardWidth, float& leopardX, float& leopardY)
{
    int platformCount = 0;
    //find platform
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (isPlatformTile(lvl[i][j]))
            {
                if (j == 0 || !isPlatformTile(lvl[i][j - 1]))
                {
                    int end = j;
                    while (end + 1 < width &&
                        isPlatformTile(lvl[i][end + 1]))
                    {
                        end++;
                    }
                    int platformWidth = (end + 1 - j) * cell_size;
                    if (platformWidth >= leopardWidth)
                        platformCount++;
                }
            }
        }
    }
    if (platformCount == 0)
        return false;
    int selectedPlatform = rand() % platformCount;
    int currentPlatform = 0;
    // Select a random suitable platform
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (isPlatformTile(lvl[i][j]))
            {
                if (j == 0 || !isPlatformTile(lvl[i][j - 1]))
                {
                    int end = j;
                    while (end + 1 < width &&
                        isPlatformTile(lvl[i][end + 1]))
                    {
                        end++;
                    }
                    int platformStart = j * cell_size;
                    int platformEnd = (end + 1) * cell_size;
                    int availableWidth =
                        platformEnd - platformStart - leopardWidth;
                    if (availableWidth >= 0)
                    {
                        if (currentPlatform == selectedPlatform)
                        {
                            int randomOffset =
                                rand() % (availableWidth + 1);
                            leopardX = platformStart + randomOffset;
                            leopardY = i * cell_size - (int)(304 * 0.25f);
                            return true;
                        }
                        currentPlatform++;
                    }
                }
            }
        }
    }
    return false;
}
void leopard(float& leopardX,float& leopardY,float groundY,float playerX,int leopardWidth,int& leopardDirection,bool& leopardJumping, float& leopardJumpVelocity, float& leopardJumpVelocityX,Clock& leopardJumpClock,Sprite& leopardSprite){
    float distance = playerX - leopardX;
    // Face Quinn
    if (distance > 0)
        leopardDirection = 1;
    else
        leopardDirection = -1;
    // Sprint towards Quinn
    if (!leopardJumping) {
        if (distance > 100)
            leopardX += leopardDirection * 5.0f;
        else if (distance < -100)
            leopardX += leopardDirection * 5.0f;
    }
    // Leap when Quinn is close
    if (distance <= 100 && distance >= -100 &&!leopardJumping && leopardJumpClock.getElapsedTime().asSeconds() >= 1.0f){
        leopardJumping = true;
        leopardJumpVelocity = -15.0f;
        leopardJumpVelocityX = leopardDirection * 6.0f;
        leopardJumpClock.restart();
    }
    // Move through the air during the leap
    if (leopardJumping){
        leopardX += leopardJumpVelocityX;
        leopardY += leopardJumpVelocity;
        // Gravity
        leopardJumpVelocity += 0.7f;
        // Return to the platform
        if (leopardY >= groundY){
            leopardY = groundY;
            leopardJumping = false;
            leopardJumpVelocity = 0;
            leopardJumpVelocityX = 0;
        }
    }
    if (leopardDirection == 1){
        leopardSprite.setScale(0.25f, 0.25f);
        leopardSprite.setPosition(leopardX, leopardY);
    }
    else{
        leopardSprite.setScale(-0.25f, 0.25f);
        leopardSprite.setPosition(
            leopardX + leopardWidth,
            leopardY);
    }
}
void tribal_warrior(char** lvl, float& warrior_x, float& warrior_y, float& warrior_speed,int warriorWidth, int warriorHeight, int cell_size, int mapheight, int mapwidth, float player_x, int& warriorDirection, bool& warriorShielding,Clock& warriorActionClock, Sprite& warriorSprite,int screen_x) {
    if (warriorActionClock.getElapsedTime().asSeconds() >= 2.0f) {
        warriorShielding = !warriorShielding;
        warriorActionClock.restart();
    }
    float distance = player_x - warrior_x;
    if (distance > -220 && distance < 220) {
            if (distance > 0)
            warriorDirection = 1;
        else
            warriorDirection = -1;
    }
    float currentSpeed = warrior_speed * warriorDirection;
    if (warriorShielding) {
        currentSpeed = currentSpeed * 0.5f;
    }
    float next_x = warrior_x + currentSpeed;
    int midRow = (int)(warrior_y + warriorHeight / 2) / cell_size;
    int feetRow = (int)(warrior_y + warriorHeight + 5) / cell_size;
    int frontCol = 0;
    if (warriorDirection == 1)
        frontCol = (int)(next_x + warriorWidth) / cell_size;
    else
        frontCol = (int)(next_x) / cell_size;
    if (next_x < 0 || next_x + warriorWidth > screen_x || frontCol < 0 || frontCol >= mapwidth) {
        warriorDirection = -warriorDirection;
    }
    else if (midRow >= 0 && midRow < mapheight && feetRow >= 0 && feetRow < mapheight) {
        char wallTile = lvl[midRow][frontCol];
        char floorTile = lvl[feetRow][frontCol];
        bool hitWall = isSolidTile(wallTile);
bool noFloor = !isPlatformTile(floorTile);
        if (hitWall || noFloor) {
            warriorDirection = -warriorDirection;
        }
        else {
            warrior_x = next_x;
        }
    }
    if (warriorDirection == 1) {
        warriorSprite.setScale(3,2.8);
        warriorSprite.setPosition(warrior_x, warrior_y);
    }
    else {
        warriorSprite.setScale(3,2.8);
        warriorSprite.setPosition(warrior_x + warriorWidth, warrior_y);
    }
}

bool findRandomFishPlatform(char** lvl, int height, int width, int cell_size,
    int fishWidth, int fishHeight, float& fishX, float& fishY)
{
    int platformCount = 0;

    // Count valid platforms
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (lvl[i][j] == 'G' || lvl[i][j] == 'N' || lvl[i][j] == 'R')
            {
                bool isStart = (j == 0);

                if (!isStart)
                {
                    char prev = lvl[i][j - 1];

                    if (prev != 'G' && prev != 'N' && prev != 'R')
                        isStart = true;
                }

                if (isStart)
                {
                    int end = j;

                    while (end + 1 < width &&
                        (lvl[i][end + 1] == 'G' ||
                         lvl[i][end + 1] == 'N' ||
                         lvl[i][end + 1] == 'R'))
                    {
                        end++;
                    }

                    int platformWidth = (end + 1 - j) * cell_size;

                    if (platformWidth >= fishWidth)
                        platformCount++;
                }
            }
        }
    }

    if (platformCount == 0)
        return false;

    int selectedPlatform = rand() % platformCount;
    int currentPlatform = 0;

    // Select a random valid platform
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (lvl[i][j] == 'G' || lvl[i][j] == 'N' || lvl[i][j] == 'R')
            {
                bool isStart = (j == 0);
                if (!isStart) {
                    char prev = lvl[i][j - 1];

                    if (prev != 'G' && prev != 'N' && prev != 'R')
                        isStart = true;
                }
                if (isStart) {
                    int end = j;
                    while (end + 1 < width &&
                        (lvl[i][end + 1] == 'G' ||
                         lvl[i][end + 1] == 'N' ||
                         lvl[i][end + 1] == 'R'))
                    {
                        end++;
                    }
                    int platformStart = j * cell_size;
                    int platformEnd = (end + 1) * cell_size;
                    int availableWidth = platformEnd - platformStart - fishWidth;
                    if (availableWidth >= 0) {
                        if (currentPlatform == selectedPlatform) {
                            int randomOffset = rand() % (availableWidth + 1);

                            fishX = platformStart + randomOffset;
                            fishY = i * cell_size - fishHeight;

                            return true;
                        }

                        currentPlatform++;
                    }
                }
            }
        }
    }

    return false;
}

void leaping_fish(float& fish_x, float& fish_y, float fishBaseY, float player_x,
                  int fishWidth, int fishHeight, int& fishDirection,
                  bool& fishJumping, float& fishVelocityY,
                  Clock& fishJumpClock, Sprite& fishSprite,
                  Sprite& fireballSprite, bool& fireballActive,float& fireball_x, float& fireball_y,
                  float& fireballVelX, float& fireballVelY,int screen_x, int screen_y) {
    if (player_x > fish_x)
        fishDirection = 1;
    else
        fishDirection = -1;
    // Leap every 1.8 seconds and launch a fireball
    if (!fishJumping && fishJumpClock.getElapsedTime().asSeconds() >= 1.8f) {
        fishJumping = true;
        fishVelocityY = -16.0f;
        fishJumpClock.restart();
        if (!fireballActive) {
            fireballActive = true;
            fireball_x = fish_x + fishWidth / 2;
            fireball_y = fish_y;
            fireballVelX = fishDirection * 7.0f;
            fireballVelY = -6.0f;
            fireballSprite.setPosition(fireball_x, fireball_y);
        }
    }
    if (fishJumping) {
        fish_y += fishVelocityY;
        fishVelocityY += 0.6f;
        if (fish_y >= fishBaseY) {
            fish_y = fishBaseY;
            fishJumping = false;
            fishVelocityY = 0;
        }
    }
    if (fishDirection == 1) {
        fishSprite.setScale(3,2.8);
        fishSprite.setPosition(fish_x, fish_y);
    }
    else {
        fishSprite.setScale(-3,2.8);
        fishSprite.setPosition(fish_x + fishWidth, fish_y);
    }
    if (fireballActive) {
        fireball_x += fireballVelX;
        fireball_y += fireballVelY;
        fireballVelY += 0.25f;
        fireballSprite.setPosition(fireball_x, fireball_y);
        if (fireball_x < 0 || fireball_x > screen_x || fireball_y > screen_y || fireball_y < 0) {
            fireballActive = false;
        }
    }
}
// Removes every J or Q tile inside the given rectangle.
// Returns true if at least one tile was destroyed.
bool destroyJQ(char** lvl, float x, float y, int w, int h, int cell_size, int height, int width){
    bool destroyed = false;
    int firstCol = (int)x / cell_size;
    int lastCol = (int)(x + w) / cell_size;
    int firstRow = (int)y / cell_size;
    int lastRow = (int)(y + h) / cell_size;
    for (int i = firstRow; i <= lastRow; i++){
        for (int j = firstCol; j <= lastCol; j++){
            if (i >= 0 && i < height && j >= 0 && j < width){
                if (lvl[i][j] == 'J' || lvl[i][j] == 'Q'){
                    lvl[i][j] = '.';
                    destroyed = true;
                }
            }
        }
    }
    return destroyed;
}
void setNumberText(Text& text, int number) {
    char digits[12];
    char display[12];
    char* dPtr = digits;
    char* ptr = display;
    int count = 0;
    if (number <= 0) {
        *ptr = '0';
        ptr++;
    }
    else {
        while (number > 0) {
            *dPtr = (char)('0' + (number % 10));
            dPtr++;
            number = number / 10;
            count++;
        }
        for (int i = 0; i < count; i++) {
            dPtr--;
            *ptr = *dPtr;
            ptr++;
        }
    }
    *ptr = '\0';
    text.setString(display);
}
    
int main(){
int screen_x = 1136;
int screen_y = 896;
RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom",Style::Resize);
window.setVerticalSyncEnabled(true);
window.setFramerateLimit(60);
const int cell_size = 64;
const int height = 11;
const int width = 18;
const int numScreens = 5;
// Level and background textures and sprites
Texture bgTex;
Sprite bgSprite;
Texture bgL3_1, bgL3_2;
Sprite bgL3Sprite1, bgL3Sprite2;
Texture blockTexture;
Sprite blockSprite;
Texture blockTexture2;
Sprite blockSprite2;
Texture yellowTexture;
Sprite yellowSprite;
Texture crackTexture;
Sprite crackSprite;
Texture shadowTexture;
Sprite shadowSprite;
Texture ladderTexture;
Sprite ladderSprite;
Texture bgTex2;
Sprite bgSprite2;
Texture netblockTexture;
Sprite netblockSprite;
Texture greyladderTexture;
Sprite greyladderSprite;
Texture greyHTexture;
Sprite greyHSprite;
Texture greyVTexture;
Sprite greyVSprite;
Texture pinkblockTexture;
Sprite pinkblockSprite;
Texture L3walkerTexture;
Texture L3fillTexture;
Texture L3smallblocksTexture;
Texture waterTexture;
Texture bluefillerTexture;
Texture secondfillerTexture;
Texture secondwalkerTexture;
Texture grassTexture;
Texture lastladderTexture;
Texture vinesTexture;
Texture bluewalkerTexture;
Sprite L3walkerSprite;
Sprite L3fillSprite;
Sprite L3smallSprite;
Sprite waterSprite;
Sprite secondfillerSprite;
Sprite secondwalkerSprite;
Sprite grassSprite;
Sprite lastladderSprite;
Sprite vinesSprite;
Sprite bluewalkerSprite;
Sprite bluefillerSprite;
bgL3_1.loadFromFile("Data/L3bg1.jpeg");
bgL3_2.loadFromFile("Data/L3bg2.jpeg");
bgTex.loadFromFile("Data/back.jpeg");
bgSprite.setPosition(0, 0);
blockTexture.loadFromFile("Data/V.png");
blockSprite.setTexture(blockTexture);
blockTexture2.loadFromFile("Data/H.png");
blockSprite2.setTexture(blockTexture2);
yellowTexture.loadFromFile("Data/yellowblock.png");
yellowSprite.setTexture(yellowTexture);
crackTexture.loadFromFile("Data/crackblock.png");
crackSprite.setTexture(crackTexture);
shadowTexture.loadFromFile("Data/shadowblock.png");
shadowSprite.setTexture(shadowTexture);
ladderTexture.loadFromFile("Data/Ladd.png");
ladderSprite.setTexture(ladderTexture);
L3walkerTexture.loadFromFile("Data/L3walker.png");
L3fillTexture.loadFromFile("Data/L3FILL.png");
L3smallblocksTexture.loadFromFile("Data/L3smallblocks.png");
waterTexture.loadFromFile("Data/water.png");
secondfillerTexture.loadFromFile("Data/secondfiller.png");
secondwalkerTexture.loadFromFile("Data/secondwalker.png");
grassTexture.loadFromFile("Data/grass.png");
lastladderTexture.loadFromFile("Data/lastladder.png");
vinesTexture.loadFromFile("Data/vines.png");
bluewalkerTexture.loadFromFile("Data/bluewalker.png");
bluefillerTexture.loadFromFile("Data/bluefiller.png");
// ASSIGN TEXTURES AFTER LOADING
// LEVEL 1 BACKGROUND
bgSprite.setTexture(bgTex);
bgSprite.setPosition(0, 0);
// LEVEL 3 BACKGROUNDS
bgL3Sprite1.setTexture(bgL3_1);
bgL3Sprite2.setTexture(bgL3_2);
// LEVEL 3 PLATFORM SPRITES
L3walkerSprite.setTexture(L3walkerTexture);
L3fillSprite.setTexture(L3fillTexture);
L3smallSprite.setTexture(L3smallblocksTexture);
waterSprite.setTexture(waterTexture);
secondfillerSprite.setTexture(secondfillerTexture);
secondwalkerSprite.setTexture(secondwalkerTexture);
grassSprite.setTexture(grassTexture);
lastladderSprite.setTexture(lastladderTexture);
vinesSprite.setTexture(vinesTexture);
bluewalkerSprite.setTexture(bluewalkerTexture);
bluefillerSprite.setTexture(bluefillerTexture);
// LEVEL 2 BLOCKS
 // Music initialisation
 Music lvlMusic;
 lvlMusic.openFromFile("Data/mus.ogg");
 lvlMusic.setVolume(20);
 lvlMusic.play();
 lvlMusic.setLoop(true);
// Player data
float player_x = 100;
float player_y = 60;
const float gravity = 1;
Clock crouchClock;
int crouchFrame = 0;
int playerDirection = 1;
Texture PlayerTexture;
Sprite PlayerSprite;
Sprite gunSprite;
Sprite grenadeSprite;
Texture stand;
Texture run1;
Texture run2;
Texture run3;
Texture runleft1;
Texture runleft2;
Texture runleft3;
Texture jumper;
Texture jumpleft;
Texture crouch1, crouch2, crouch3, crouch4;
Texture crouchleft1, crouchleft2, crouchleft3, crouchleft4;
// GUN TEXTURES
Texture gun1, gun2, gun3;
// GRENADE TEXTURES
Texture grenade1, grenade2, grenade3;
Texture laserimg1;
Texture laserimg;
Texture gunimg;
Texture gunimg1;
Texture Grenadeimg;
Texture Grenadeimg1;
// HUD WEAPON SPRITES
Sprite  laserimg1Sprite;
Sprite gunimg1Sprite;
Sprite Grenadeimg1Sprite;
Texture duckRight;
Texture duckLeft;
Texture slash1, slash2, slash3, slash4, slash5;
Texture ladderClimb1;
Texture ladderClimb2;
Texture slashl1, slashl2, slashl3, slashl4, slashl5;
// Spiked Crawlers
const int crawlerCount = 4;
Texture crawler1;
Texture crawlerdown;
crawler1.loadFromFile("Data/crawler1.png");
crawlerdown.loadFromFile("Data/crawlerdown.png");
int crawlerwidth = crawler1.getSize().x * 3;
int crawlerheight = crawler1.getSize().y * 2.8;
Sprite crawlerSprite[crawlerCount];
float crawler_x[crawlerCount];
float crawler_y[crawlerCount];
float crawlerspeed[crawlerCount] = {2, 2, 2, 2};
// Screen assignments: first, second, fourth and fifth screens
int crawlerscreen[crawlerCount] = {0, 1, 3, 4};
bool crawleralive[crawlerCount] = {true, true, true, true};
Clock crawlerTime[crawlerCount];
int crawlerAnimationFrame[crawlerCount] = {0, 0, 0, 0};
// AMMO REFILL
Texture ammoDropTexture;
Sprite ammoDropSprite[crawlerCount];
int ammoDropWidth;
int ammoDropHeight;
float ammoDrop_x[crawlerCount];
float ammoDrop_y[crawlerCount];
bool ammoDropVisible[crawlerCount] = {false, false, false, false};
bool crawlerAmmoDropped[crawlerCount] = {false, false, false, false};
// GREEN SHOOTERS
const int greenShooterCount = 4;
Texture greenShooterLeft;
Texture greenShooterRight;
Texture enemyBulletLeft;
Texture enemyBulletRight;
greenShooterLeft.loadFromFile("Data/green_shooter.png");
greenShooterRight.loadFromFile("Data/green_shooter1.png");
enemyBulletLeft.loadFromFile("Data/bulletenemy.png");
enemyBulletRight.loadFromFile("Data/bulletenemy1.png");
int greenShooterWidth = greenShooterRight.getSize().x * 0.25f;
int greenShooterHeight = greenShooterRight.getSize().y * 0.25f;
Sprite greenShooterSprite[greenShooterCount];
float greenShooter_x[greenShooterCount];
float greenShooter_y[greenShooterCount];
// One shooter on screens 1, 2, 4 and 5.
int greenShooterScreen[greenShooterCount] = {0, 1, 3, 4};
bool greenShooterAlive[greenShooterCount] ={true, true, true, true};
// true means the next shot is to the right.
bool greenShooterShootRight[greenShooterCount] ={true, true, true, true};
Clock greenShooterClock[greenShooterCount];
// Each shooter has its own bullet.
Sprite enemyBulletSprite[greenShooterCount];
bool enemyBulletActive[greenShooterCount] ={false, false, false, false};
float enemyBullet_x[greenShooterCount] = {0, 0, 0, 0};
float enemyBullet_y[greenShooterCount] = {0, 0, 0, 0};
int enemyBulletDirection[greenShooterCount] ={1, 1, 1, 1};
// LEOPARD VARIABLES 
const int leopardCount = 10;
// Load the one Leopard image
Texture leopardTexture;
if (!leopardTexture.loadFromFile("Data/leopard1.png")){
    cout << "Failed to load Leopard image!" << endl;
}
Sprite leopardSprite[leopardCount];
// Image dimensions after scaling
int leopardWidth = leopardTexture.getSize().x * 0.25f;
int leopardHeight = leopardTexture.getSize().y * 0.25f;
// Leopard positions
float leopard_x[leopardCount];
float leopard_y[leopardCount];
float leopardGroundY[leopardCount];
// Exactly 2 Leopards on each screen
int leopardScreen[leopardCount] ={0, 0, 1, 1, 2, 2, 3, 3, 4, 4};
// Alive or defeated
bool leopardAlive[leopardCount] ={true, true, true, true, true,true, true, true, true, true};
// Direction: 1 = right, -1 = left
int leopardDirection[leopardCount] ={1, -1, 1, -1, 1, -1, 1, -1, 1, -1};
// Jump states
bool leopardJumping[leopardCount] ={false, false, false, false, false,false, false, false, false, false};
float leopardJumpVelocity[leopardCount] ={0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
float leopardJumpVelocityX[leopardCount] ={0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
// Separate jump clock for every Leopard
Clock leopardJumpClock[leopardCount];
// TRIBAL WARRIOR VARIABLES 
const int warriorCount = 8;
Texture warriorTexture;
if (!warriorTexture.loadFromFile("Data/tribalwarrior.png")) {
    cout << "Failed to load Tribal Warrior image!" << endl;
}
Sprite warriorSprite[warriorCount];
int warriorWidth = warriorTexture.getSize().x *3;
int warriorHeight = warriorTexture.getSize().y *2.8;
float warrior_x[warriorCount];
float warrior_y[warriorCount];
float warriorSpeed[warriorCount] = {2.5f, 2.5f, 2.5f, 2.5f, 2.5f, 2.5f, 2.5f, 2.5f};
// 8 Tribal Warriors distributed randomly across the 5 screens
int warriorScreen[warriorCount];
bool warriorAlive[warriorCount] = {true, true, true, true, true, true, true, true};
int warriorDirection[warriorCount] = {1, -1, 1, -1, 1, -1, 1, -1};
bool warriorShielding[warriorCount] = {false, true, false, true, false, true, false, true};
Clock warriorActionClock[warriorCount];
// LEAPING FISH VARIABLES 
const int fishCount = 10;
Texture fishTexture;
Texture fireballTexture;
if (!fishTexture.loadFromFile("Data/fish.png")) {
    cout << "Failed to load fish image!" << endl;
}
if (!fireballTexture.loadFromFile("Data/fireball.png")) {
    cout << "Failed to load fireball image!" << endl;
}
Sprite fishSprite[fishCount];
int fishWidth = fishTexture.getSize().x *3;
int fishHeight = fishTexture.getSize().y *2.8;
float fish_x[fishCount];
float fish_y[fishCount];
float fishBaseY[fishCount];
int fishScreen[fishCount];
bool fishAlive[fishCount] = {false, false, false, false, false, false, false, false, false, false};
int fishDirection[fishCount] = {1, -1, 1, -1, 1, -1, 1, -1, 1, -1};
bool fishJumping[fishCount] = {false, false, false, false, false, false, false, false, false, false};
float fishVelocityY[fishCount] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
Clock fishJumpClock[fishCount];
Sprite fireballSprite[fishCount];
int fireballWidth = fireballTexture.getSize().x *3;
int fireballHeight = fireballTexture.getSize().y *2.8;
bool fireballActive[fishCount] = {false, false, false, false, false, false, false, false, false, false};
float fireball_x[fishCount] = {0};
float fireball_y[fishCount] = {0};
float fireballVelX[fishCount] = {0};
float fireballVelY[fishCount] = {0};
// Blue Jumping Enemies
const int enemyCount = 5;
Texture enemy1, enemy2;
enemy1.loadFromFile("Data/jumping_enemy1.png");
enemy2.loadFromFile("Data/jumping_enemy2.png");
Sprite blueEnemySprite[enemyCount];
float enemy_x[enemyCount] = {500, 300, 700, 400, 600};
float enemy_y[enemyCount] = {100, 100, 100, 100, 100};
float enemy_speed[enemyCount] = {2, 2, 2, 2, 2};
float enemy_velocityY[enemyCount] = {0, 0, 0, 0, 0};
bool enemyOnGround[enemyCount] = {false, false, false, false, false};
bool enemyAlive[enemyCount] = {true, true, true, true, true};
bool enemySpawned[enemyCount] = {false, false, false, false, false};
int enemyWidth = 58;
int enemyHeight = 104;
int enemyScreen[enemyCount] = {0, 1, 2,3, 4};
// Random spawning order
int spawnOrder[enemyCount] = {0, 1, 2, 3, 4};
srand(time(0));
for (int i = enemyCount - 1; i > 0; i--){
  int j = rand() % (i + 1);
  int temp = spawnOrder[i];
  spawnOrder[i] = spawnOrder[j];
  spawnOrder[j] = temp;
}
for (int i = 0; i < enemyCount; i++){
  blueEnemySprite[i].setTexture(enemy1);
  blueEnemySprite[i].setScale(0.2, 0.2);
}
// Spawning control
int nextEnemy = 0;
Clock spawnClock;
float nextSpawnTime = 3.0;
// Flying Insect Enemy Setup
   Texture insect1;
   Texture insect2;
   insect1.loadFromFile("Data/insect1.png");
   insect2.loadFromFile("Data/insect2.png");
const int insectCount = 7;
Sprite insectSprite[insectCount];
int insectWidth = insect1.getSize().x * 3;
int insectHeight = insect1.getSize().y * 2.8;
bool insectAlive[insectCount];
int insectScreen[insectCount];
float insect_start_x[insectCount];
float insect_end_x[insectCount];
float insect_x[insectCount];
float insect_y[insectCount];
float insect_base_y[insectCount];
float insect_hover_offset[insectCount];
int insect_hover_dir[insectCount];
float insect_speed[insectCount];
Clock insectClock[insectCount];
int insectAnimFrame[insectCount] = {0};
Clock attackClock;
int attackFrame = 0;
bool attacking = false;
bool attackKeyWasPressed = false;
bool airAttack = false;
bool whipHitDone = false;
// Weapon selection
int selectedWeapon = 1;
// Gun
bool gunAttacking = false;
int gunFrame = 0;
Clock gunClock;
// Grenade
bool grenadeAttacking = false;
int grenadeFrame = 0;
Clock grenadeClock;
   Clock runningClock;
  int runningFrame = 0;
  int attackDirection = 1;
  bool onGround = false;
bool onLadder = false;
float playerHealth = 10000.0f;
Clock damageClock;
Clock ladderClock;
int ladderFrame = 0;
int bulletsLeft = 10;
int grenadesLeft = 3;
// BULLET PROJECTILE
Texture bulletTexture;
Sprite bulletSprite;
bool bulletActive = false;
bool bulletShotDone = false;
float bullet_x = 0;
float bullet_y = 0;
int bulletDirection = 1;
int bulletScreen = 0;
// GRENADE PROJECTILE
Texture grenadeProjectile1;
Texture grenadeProjectile2;
bool grenadeProjectileActive = false;
bool grenadeThrownDone = false;
bool grenadeExploding = false;
Clock grenadeExplosionClock;
float grenade_x = 0;
float grenade_y = 0;
float grenade_velocityX = 0;
float grenade_velocityY = 0;
int grenadeDirection = 1;
int grenadeScreen = 0;
// Health bar display
Font healthFont;
if (!healthFont.loadFromFile("Data/DejaVuSans.ttf"))
{
   cout << "Font not found!" << endl;
}
Text healthBar;
healthBar.setFont(healthFont);
healthBar.setCharacterSize(40);
healthBar.setFillColor(Color::Yellow);
healthBar.setPosition(150, 720);
Text healthLabel;
healthLabel.setFont(healthFont);
Text menuTitle;
Text level1Option;
Text level2Option;
Text level3Option;
Text pauseTitle;
Text resumeOption;
Text menuOption;
menuTitle.setFont(healthFont);
menuTitle.setString("VICE: PROJECT DOOM");
menuTitle.setCharacterSize(55);
menuTitle.setPosition(300, 150);
level1Option.setFont(healthFont);
level1Option.setString("LEVEL 1");
level1Option.setCharacterSize(35);
level1Option.setPosition(450, 300);
level2Option.setFont(healthFont);
level2Option.setString("LEVEL 2");
level2Option.setCharacterSize(35);
level2Option.setPosition(450, 380);
level3Option.setFont(healthFont);
level3Option.setString("LEVEL 3");
level3Option.setCharacterSize(35);
level3Option.setPosition(450, 460);
pauseTitle.setFont(healthFont);
pauseTitle.setString("PAUSED");
pauseTitle.setCharacterSize(55);
pauseTitle.setPosition(450, 300);
resumeOption.setFont(healthFont);
resumeOption.setString("Press P to Resume");
resumeOption.setCharacterSize(30);
resumeOption.setPosition(400, 400);
menuOption.setFont(healthFont);
menuOption.setString("Press M for Main Menu");
menuOption.setCharacterSize(30);
menuOption.setPosition(365, 460);
healthLabel.setString("HEALTH");
healthLabel.setCharacterSize(25);
healthLabel.setFillColor(Color::Yellow);
healthLabel.setPosition(25, 730);
  float offset_y = 0;
  float velocityY = 0;
  float terminal_Velocity = 20;
  int PlayerHeight = 96;
  int PlayerWidth = 54;
  int PlayerSpriteHeight = 34;
stand.loadFromFile("Data/stand.png");
run1.loadFromFile("Data/run1.png");
run2.loadFromFile("Data/run2.png");
run3.loadFromFile("Data/run3.png");
runleft1.loadFromFile("Data/runleft1.png");
runleft2.loadFromFile("Data/runleft2.png");
runleft3.loadFromFile("Data/runleft3.png");
jumper.loadFromFile("Data/jump.png");
jumpleft.loadFromFile("Data/jumpleft.png");
crouch1.loadFromFile("Data/crouchr1.png");
crouch2.loadFromFile("Data/crouchr2.png");
crouch3.loadFromFile("Data/crouchr3.png");
crouch4.loadFromFile("Data/crouchr4.png");
crouchleft1.loadFromFile("Data/crouchl1.png");
crouchleft2.loadFromFile("Data/crouchl2.png");
crouchleft3.loadFromFile("Data/crouchl3.png");
crouchleft4.loadFromFile("Data/crouchl4.png");
duckRight.loadFromFile("Data/duckr.png");
duckLeft.loadFromFile("Data/duckl.png");
slash1.loadFromFile("Data/slash1.png");
slash2.loadFromFile("Data/slash2.png");
slash3.loadFromFile("Data/slash3.png");
slash4.loadFromFile("Data/slash4.png");
slash5.loadFromFile("Data/slash5.png");
slashl1.loadFromFile("Data/slashl1.png");
slashl2.loadFromFile("Data/slashl2.png");
slashl3.loadFromFile("Data/slashl3.png");
slashl4.loadFromFile("Data/slashl4.png");
slashl5.loadFromFile("Data/slashl5.png");
gun1.loadFromFile("Data/gun1.png");
gun2.loadFromFile("Data/gun2.png");
gun3.loadFromFile("Data/gun3.png");
grenade1.loadFromFile("Data/grenade1.png");
grenade2.loadFromFile("Data/grenade2.png");
grenade3.loadFromFile("Data/grenade3.png");
ladderClimb1.loadFromFile("Data/climb1.png");
ladderClimb2.loadFromFile("Data/climb2.png");
// LOAD LEVEL 2 BLOCKS
netblockTexture.loadFromFile("Data/netblock.png");
greyladderTexture.loadFromFile("Data/greyladder.png");
greyHTexture.loadFromFile("Data/greyH.png");
greyVTexture.loadFromFile("Data/greyV.png");
pinkblockTexture.loadFromFile("Data/pinkblock.png");
bgTex2.loadFromFile("Data/bg2.jpeg");
bgSprite2.setTexture(bgTex2);
bgSprite2.setPosition(0, 0);
// SET TEXTURES
netblockSprite.setTexture(netblockTexture);
greyladderSprite.setTexture(greyladderTexture);
greyHSprite.setTexture(greyHTexture);
greyVSprite.setTexture(greyVTexture);
pinkblockSprite.setTexture(pinkblockTexture);
netblockSprite.setScale(0.5f, 0.5f);
pinkblockSprite.setScale(0.5f, 0.5f);
// LOAD HUD WEAPON ICONS
laserimg1.loadFromFile("Data/laserimg1.png");
laserimg.loadFromFile("Data/laserimg.png");
gunimg1.loadFromFile("Data/gunimg1.png");
gunimg.loadFromFile("Data/gunimg.png");
Grenadeimg1.loadFromFile("Data/Grenadeimg1.png");
Grenadeimg.loadFromFile("Data/Grenadeimg.png");
PlayerSprite.setTexture(stand);
PlayerSprite.setScale(3, 2.8);
PlayerSprite.setTextureRect(IntRect(0,0,18,34));
PlayerSprite.setPosition(player_x, player_y);
gunSprite.setTexture(gun1);
grenadeSprite.setTexture(grenade1);
PlayerSprite.setPosition(player_x, player_y);
bulletTexture.loadFromFile("Data/bullet.png");
grenadeProjectile1.loadFromFile("Data/gred1.png");
grenadeProjectile2.loadFromFile("Data/gred2.png");
bulletSprite.setTexture(bulletTexture);
grenadeSprite.setTexture(grenadeProjectile1);
// INITIAL HUD ICONS
laserimg1Sprite.setTexture(laserimg1);
gunimg1Sprite.setTexture(gunimg1);
Grenadeimg1Sprite.setTexture(Grenadeimg1);
// ICON SIZE
laserimg1Sprite.setScale(2, 2);
gunimg1Sprite.setScale(2, 2);
Grenadeimg1Sprite.setScale(2, 2);
// ICON POSITIONS
laserimg1Sprite.setPosition(650, 790);
gunimg1Sprite.setPosition(750, 790);
Grenadeimg1Sprite.setPosition(850,790);
// AMMO TEXT UNDER WEAPON ICONS
Text laserAmmoText;
Text gunAmmoText;
Text grenadeAmmoText;
laserAmmoText.setFont(healthFont);
gunAmmoText.setFont(healthFont);
grenadeAmmoText.setFont(healthFont);
laserAmmoText.setCharacterSize(18);
gunAmmoText.setCharacterSize(18);
grenadeAmmoText.setCharacterSize(18);
laserAmmoText.setFillColor(Color::Yellow);
gunAmmoText.setFillColor(Color::Yellow);
grenadeAmmoText.setFillColor(Color::Yellow);
laserAmmoText.setString("Unlimited");
laserAmmoText.setPosition(630, 860);
gunAmmoText.setPosition(765, 860);
grenadeAmmoText.setPosition(865, 860);
// LEVEL INTRO SCREEN
Text levelTitle;
levelTitle.setFont(healthFont);
levelTitle.setString("LEVEL 2\n\nPress ENTER to continue");
levelTitle.setCharacterSize(55);
levelTitle.setFillColor(Color::White);
levelTitle.setPosition(350, 320);
levelTitle.setStyle(Text::Bold);
  // Creating 3D level array [numScreens][height][width]
  char*** levelScreens = new char**[numScreens];
for (int s = 0; s < numScreens; s += 1) {
 levelScreens[s] = new char*[height];
      for (int i = 0; i < height; i += 1){
levelScreens[s][i] = new char[width];
      }}
  // Load all 6 screens from text file
  loadLevel("Data/level1.txt", levelScreens, numScreens, height, width);
// DOUBLE JUMP POWER-UPS
Texture doubleJumpTexture;
Sprite doubleJumpSprite[numScreens];
const int powerupWidth = 60;
const int powerupHeight = 56;
float powerup_x[numScreens];
float powerup_y[numScreens];
bool powerupVisible[numScreens] = {false, false, false, false, false};
Clock powerupClock[numScreens];
bool doubleJumpAvailable = false;
bool spaceWasPressed = false;
doubleJumpTexture.loadFromFile("Data/powerup.png");
// INITIALISE POWER-UPS ON ALL SCREENS
for (int i = 0; i < numScreens; i++)
{
    doubleJumpSprite[i].setTexture(doubleJumpTexture);
    doubleJumpSprite[i].setScale(0.15f, 0.15f);
    bool found = findRandomPowerupPlatform(
        levelScreens[i], height, width,
        cell_size, powerupWidth, powerupHeight,
        powerup_x[i], powerup_y[i]);
    if (found)
    {
        powerupVisible[i] = true;
        doubleJumpSprite[i].setPosition(
            powerup_x[i], powerup_y[i]);
    }
    powerupClock[i].restart();
}
// TIME DILATION POWER-UP
Texture timeDilationTexture;
Sprite timeDilationSprite[numScreens];
const int timeDilationWidth = 80;
const int timeDilationHeight = 53;
float timeDilation_x[numScreens];
float timeDilation_y[numScreens];
bool timeDilationVisible[numScreens] = {false, false, false, false, false};
Clock timeDilationPowerupClock[numScreens];
bool timeDilationActive = false;
Clock timeDilationClock;
float enemySpeedMultiplier = 1.0f;
int enemySlowFrame = 0;
bool updateEnemiesThisFrame = true;
// LOAD TIME DILATION TEXTURE
timeDilationTexture.loadFromFile("Data/time_dilation.png");
// INITIALISE TIME DILATION POWER-UPS ON ALL SCREENS
for (int i = 0; i < numScreens; i++)
{
    timeDilationSprite[i].setTexture(timeDilationTexture);
    timeDilationSprite[i].setScale(0.15f, 0.15f);
    bool found = findRandomPowerupPlatform(
        levelScreens[i], height, width,
        cell_size, timeDilationWidth, timeDilationHeight,
        timeDilation_x[i], timeDilation_y[i]);
    if (found)
    {
        timeDilationVisible[i] = true;
        timeDilationSprite[i].setPosition(
            timeDilation_x[i], timeDilation_y[i]);
    }
    timeDilationPowerupClock[i].restart();
}
// HEALTH REGENERATION POWER-UP
Texture healthRegenerationTexture;
Sprite healthRegenerationSprite[numScreens];
const int healthRegenerationWidth = 60;
const int healthRegenerationHeight = 64;
float healthRegeneration_x[numScreens];
float healthRegeneration_y[numScreens];
bool healthRegenerationVisible[numScreens] =
    {false, false, false, false, false};
Clock healthRegenerationSpawnClock[numScreens];
Clock healthRegenerationVisibleClock[numScreens];
bool healthRegenerationActive = false;
Clock healthRegenerationClock;
Clock healthRestoredClock;
// LOAD HEALTH REGENERATION TEXTURE
healthRegenerationTexture.loadFromFile("Data/health_regeneration.png");
// INITIALISE HEALTH REGENERATION ON ALL SCREENS
for (int i = 0; i < numScreens; i++)
{
    healthRegenerationSprite[i].setTexture(
        healthRegenerationTexture);
    healthRegenerationSprite[i].setScale(0.15f, 0.15f);
    healthRegenerationSpawnClock[i].restart();
}
// LOAD AMMO REFILL
ammoDropTexture.loadFromFile("Data/ammo_refill.png");
ammoDropWidth = ammoDropTexture.getSize().x * 0.15f;
ammoDropHeight = ammoDropTexture.getSize().y * 0.15f;
for (int i = 0; i < crawlerCount; i++)
{
    ammoDropSprite[i].setTexture(ammoDropTexture);
    ammoDropSprite[i].setScale(0.15f, 0.15f);
}
  for (int i = 0; i < crawlerCount; i++)
{crawlerSprite[i].setTexture(crawler1);
  crawlerSprite[i].setScale(3, 2.8);
  bool found = findCrawlerPlatform(levelScreens[crawlerscreen[i]], height, width, cell_size,crawlerwidth, crawlerheight, crawler_x[i], crawler_y[i]);
  if (!found){  
   cout << "No suitable platform for crawler " << i << endl;
  }
}
// INITIALISE GREEN SHOOTERS
for (int i = 0; i < greenShooterCount; i++){
    greenShooterSprite[i].setTexture(greenShooterRight);
    greenShooterSprite[i].setScale(0.25f, 0.25f);
    enemyBulletSprite[i].setScale(0.25f, 0.25f);
    bool found = findCrawlerPlatform(levelScreens[greenShooterScreen[i]],height, width, cell_size,greenShooterWidth, greenShooterHeight, greenShooter_x[i], greenShooter_y[i]);
    if (!found){
        cout << "No suitable platform for Green Shooter "
             << i << endl;
    }
    greenShooterClock[i].restart();
}
// initalize leopards
for (int i = 0; i < leopardCount; i++)
{
    leopardSprite[i].setTexture(leopardTexture);
    leopardSprite[i].setScale(0.25f, 0.25f);
    bool found = findRandomLeopardPlatform(levelScreens[leopardScreen[i]], height,width,cell_size,leopardWidth,leopard_x[i],  leopard_y[i]);
    leopardGroundY[i] = leopard_y[i];
    if (!found){
        leopardAlive[i] = false;
        cout << "No suitable platform for Leopard "
             << i << endl;
    }
    leopardJumpClock[i].restart();
}
for (int i = 0; i < warriorCount; i++) { 
warriorSprite[i].setTexture(warriorTexture); 
warriorSprite[i].setScale(0.25f,0.25f); 
warriorScreen[i] = rand() % numScreens; 
warriorAlive[i] = false;
 warriorActionClock[i].restart(); } 
//leaping fish
for (int i = 0; i < fishCount; i++) { 
fishSprite[i].setTexture(fishTexture);
 fishSprite[i].setScale(0.25f,0.25f);
 fireballSprite[i].setTexture(fireballTexture); 
fireballSprite[i].setScale(0.25f, 0.25f);
 fishAlive[i] = false; } 
for (int i = 0; i < insectCount; i++){
    insectSprite[i].setTexture(insect1);
    insectSprite[i].setScale(3.0f, 2.8f);
    insectAlive[i] = (i < numScreens);
    insectScreen[i] = i % numScreens;
    insect_start_x[i] = 250.0f;
    insect_end_x[i] = 750.0f;
    insect_x[i] = 400.0f;
    insect_base_y[i] = 5.0f * cell_size;
    insect_y[i] = insect_base_y[i];
    insect_hover_offset[i] = 0.0f;
    insect_hover_dir[i] = 1;
    insect_speed[i] = 3.0f;
}
 int currentScreen = 0;
int currentLevel = 1;
const int MENU = 0;
const int PLAYING = 1;
const int PAUSED = 2;
const int LEVEL_INTRO = 3;
bool levelIntroScreen = false;
int gameState = MENU;
int nextLevel = 1;
bool spawnLevel3Enemies = false;
bool pauseKeyWasPressed = false;
// CRACK BLOCKS
bool crackFalling = false;
int crackRow = -1;
int crackStartCol = -1;
int crackEndCol = -1;
float crackOffset = 0;
  Event ev;
  // Main loop
  while (window.isOpen()){
  while (window.pollEvent(ev)){  if (ev.type == Event::Closed)
          {window.close();}
      }
// MAIN MENU
if (gameState == MENU)
{
    if (Mouse::isButtonPressed(Mouse::Left))
    {
        if (level1Option.getGlobalBounds().contains(
            Mouse::getPosition(window).x, Mouse::getPosition(window).y))
        {
            currentLevel = 1;
            loadLevel("Data/level1.txt", levelScreens,
                      numScreens, height, width);
// RESET ALL POWER-UPS FOR THE NEW LEVEL
for (int i = 0; i < numScreens; i++)
{
    // DOUBLE JUMP
    powerupVisible[i] = false;
    powerupClock[i].restart();
    // TIME DILATION
    timeDilationVisible[i] = false;
    timeDilationPowerupClock[i].restart();
    // HEALTH REGENERATION
    healthRegenerationVisible[i] = false;
    healthRegenerationSpawnClock[i].restart();
    healthRegenerationVisibleClock[i].restart();
}
// RESET ACTIVE POWER-UP EFFECTS
doubleJumpAvailable = false;
timeDilationActive = false;
enemySpeedMultiplier = 1.0f;
enemySlowFrame = 0;
updateEnemiesThisFrame = true;
healthRegenerationActive = false;
// RESET HEALTH AND AMMUNITION FOR LEVEL 1
playerHealth = 10000.0f;
bulletsLeft = 10;
grenadesLeft = 3;
bulletActive = false;
grenadeProjectileActive = false;
grenadeExploding = false;
selectedWeapon = 1;
            currentScreen = 0;
            gameState = PLAYING;
        }
        else if (level2Option.getGlobalBounds().contains(
            Mouse::getPosition(window).x, Mouse::getPosition(window).y))
        {
            currentLevel = 2;
            loadLevel("Data/level2.txt", levelScreens,
                      numScreens, height, width);
// RESET ALL POWER-UPS FOR THE NEW LEVEL
for (int i = 0; i < numScreens; i++)
{
    // DOUBLE JUMP
    powerupVisible[i] = false;
    powerupClock[i].restart();
    // TIME DILATION
    timeDilationVisible[i] = false;
    timeDilationPowerupClock[i].restart();
    // HEALTH REGENERATION
    healthRegenerationVisible[i] = false;
    healthRegenerationSpawnClock[i].restart();
    healthRegenerationVisibleClock[i].restart();
}
// RESET ACTIVE POWER-UP EFFECTS
doubleJumpAvailable = false;
timeDilationActive = false;
enemySpeedMultiplier = 1.0f;
enemySlowFrame = 0;
updateEnemiesThisFrame = true;
healthRegenerationActive = false;
for (int i = 0; i < warriorCount; i++) {
 warriorScreen[i] = rand() % numScreens; 
warriorAlive[i] = true; 
bool found = findCrawlerPlatform(levelScreens[warriorScreen[i]], height, width, cell_size, warriorWidth, warriorHeight, warrior_x[i], warrior_y[i]);
 if (!found) {
 warriorAlive[i] = false; }
 warriorActionClock[i].restart(); } 
            currentScreen = 0;
            gameState = PLAYING;
        }
        else if (level3Option.getGlobalBounds().contains(
           Mouse::getPosition(window).x, Mouse::getPosition(window).y))
        {
            currentLevel = 3;
            loadLevel("Data/level3.txt", levelScreens,
                      numScreens, height, width);
// RESET ALL POWER-UPS FOR THE NEW LEVEL
for (int i = 0; i < numScreens; i++)
{
    // DOUBLE JUMP
    powerupVisible[i] = false;
    powerupClock[i].restart();
    // TIME DILATION
    timeDilationVisible[i] = false;
    timeDilationPowerupClock[i].restart();
    // HEALTH REGENERATION
    healthRegenerationVisible[i] = false;
    healthRegenerationSpawnClock[i].restart();
    healthRegenerationVisibleClock[i].restart();
}
// RESET ACTIVE POWER-UP EFFECTS
doubleJumpAvailable = false;
timeDilationActive = false;
enemySpeedMultiplier = 1.0f;
enemySlowFrame = 0;
updateEnemiesThisFrame = true;
healthRegenerationActive = false;
// RESET HEALTH AND AMMUNITION FOR LEVEL 3
playerHealth = 10000.0f;
bulletsLeft = 10;
grenadesLeft = 3;
// RESET WEAPON ANIMATIONS
selectedWeapon = 1;
attacking = false;
attackFrame = 0;
airAttack = false;
whipHitDone = false;
gunAttacking = false;
gunFrame = 0;
bulletShotDone = false;
grenadeAttacking = false;
grenadeFrame = 0;
grenadeThrownDone = false;
// REMOVE PREVIOUS PROJECTILES
bulletActive = false;
grenadeProjectileActive = false;
grenadeExploding = false;
bullet_x = 0;
bullet_y = 0;
grenade_x = 0;
grenade_y = 0;
grenade_velocityX = 0;
grenade_velocityY = 0;
// RESET WEAPON ICONS
laserimg1Sprite.setTexture(laserimg);
gunimg1Sprite.setTexture(gunimg1);
Grenadeimg1Sprite.setTexture(Grenadeimg1);
// 2. SPAWN 8 TRIBAL WARRIORS
for (int i = 0; i < warriorCount; i++)
{
    warriorScreen[i] = i % numScreens;
    warriorSprite[i].setTexture(warriorTexture);
    warriorSprite[i].setScale(0.25f, 0.25f);
    warriorAlive[i] = true;
    bool found = findCrawlerPlatform(
        levelScreens[warriorScreen[i]], height, width,
        cell_size, warriorWidth, warriorHeight,
        warrior_x[i], warrior_y[i]);
    if (!found)
        warriorAlive[i] = false;
    warriorDirection[i] = (i % 2 == 0) ? 1 : -1;
    warriorShielding[i] = (i % 2 != 0);
    warriorActionClock[i].restart();
}
// 3. SPAWN 10 LEOPARDS
for (int i = 0; i < leopardCount; i++)
{
    leopardSprite[i].setTexture(leopardTexture);
    leopardSprite[i].setScale(0.25f, 0.25f);
    leopardAlive[i] = true;
    bool found = findRandomLeopardPlatform(
        levelScreens[leopardScreen[i]],
        height, width, cell_size,
        leopardWidth, leopard_x[i], leopard_y[i]);
    leopardGroundY[i] = leopard_y[i];
    if (!found)
        leopardAlive[i] = false;
    leopardJumping[i] = false;
    leopardJumpVelocity[i] = 0;
    leopardJumpVelocityX[i] = 0;
    leopardJumpClock[i].restart();
}
// 4. SPAWN 7 FLYING INSECTS
for (int i = 0; i < insectCount; i++)
{
    insectAlive[i] = true;
    insectScreen[i] = i % numScreens;
    insect_x[i] = 200.0f + (i % 3) * 250.0f;
    insect_start_x[i] = 100.0f;
    insect_end_x[i] = 950.0f;
    insect_base_y[i] = 5.0f * cell_size;
    insect_y[i] = insect_base_y[i];
    insect_hover_offset[i] = 0.0f;
    insect_hover_dir[i] = 1;
    insect_speed[i] = 3.0f;
    insectSprite[i].setTexture(insect1);
    insectSprite[i].setScale(3.0f, 2.8f);
    insectClock[i].restart();
}
// 5. SPAWN 5 BLUE JUMPING ENEMIES
for (int i = 0; i < enemyCount; i++)
{
    enemyScreen[i] = i;
    enemy_x[i] = 250.0f;
    enemy_y[i] = 100.0f;
    enemy_velocityY[i] = 0;
    enemyOnGround[i] = false;
    enemyAlive[i] = true;
    enemySpawned[i] = true;
    enemy_speed[i] = 2.0f;
    blueEnemySprite[i].setTexture(enemy1);
    blueEnemySprite[i].setScale(0.2f, 0.2f);
}
// Prevent the Level 1 timed spawning system
// from interfering with Level 3.
nextEnemy = enemyCount;
spawnClock.restart();

// SPAWN 10 LEAPING FISH ON RANDOM PLATFORMS IN LEVEL 3
 for (int i = 0; i < fishCount; i++) { 
fishScreen[i] = rand() % numScreens;
 fireballActive[i] = false; 
fishJumping[i] = false; 
fishVelocityY[i] = 0; 
bool found = findRandomFishPlatform(levelScreens[fishScreen[i]], height, width, cell_size, fishWidth, fishHeight, fish_x[i], fish_y[i]);
 fishBaseY[i] = fish_y[i]; 
fishAlive[i] = found;
 fishJumpClock[i].restart(); } 
            currentScreen = 0;
            gameState = PLAYING;
        }
    }
    window.clear(Color::Black);
    window.draw(menuTitle);
    window.draw(level1Option);
    window.draw(level2Option);
    window.draw(level3Option);
    window.display();
    continue;
}
// PAUSE / RESUME
bool pausePressed = Keyboard::isKeyPressed(Keyboard::P);
if (pausePressed && !pauseKeyWasPressed)
{
    if (gameState == PLAYING)
        gameState = PAUSED;
    else if (gameState == PAUSED)
        gameState = PLAYING;
}
pauseKeyWasPressed = pausePressed;
if (gameState == PAUSED)
{
    window.clear(Color::Black);
    window.draw(pauseTitle);
    window.draw(resumeOption);
    window.draw(menuOption);
    window.display();
    if (Keyboard::isKeyPressed(Keyboard::M))
    {
        gameState = MENU;
    }
    continue;
}
      // Pressing escape to close
      if (Keyboard::isKeyPressed(Keyboard::Escape)){
 window.close();
      }
// LEVEL TRANSITION SCREEN
if (levelIntroScreen)
{
    window.clear(Color::Black);
    window.draw(levelTitle);
    window.display();
    if (Keyboard::isKeyPressed(Keyboard::Enter))
    {
        // LOAD LEVEL 2
               if (nextLevel == 3){
            loadLevel("Data/level3.txt", levelScreens, numScreens, height, width);
            currentLevel = 3;
spawnLevel3Enemies = true;
        }
        else{
            loadLevel("Data/level2.txt", levelScreens, numScreens, height, width);
// RESET ALL POWER-UPS FOR THE NEW LEVEL
for (int i = 0; i < numScreens; i++)
{
    // DOUBLE JUMP
    powerupVisible[i] = false;
    powerupClock[i].restart();
    // TIME DILATION
    timeDilationVisible[i] = false;
    timeDilationPowerupClock[i].restart();
    // HEALTH REGENERATION
    healthRegenerationVisible[i] = false;
    healthRegenerationSpawnClock[i].restart();
    healthRegenerationVisibleClock[i].restart();
}
// RESET ACTIVE POWER-UP EFFECTS
doubleJumpAvailable = false;
timeDilationActive = false;
enemySpeedMultiplier = 1.0f;
enemySlowFrame = 0;
updateEnemiesThisFrame = true;
healthRegenerationActive = false;
            currentLevel = 2;
        }
// RESET LEVEL 1 ENEMIES AND THEIR DROPS
for (int i = 0; i < crawlerCount; i++)
{
    crawleralive[i] = false;
    ammoDropVisible[i] = false;
    crawlerAmmoDropped[i] = false;
}
for (int i = 0; i < enemyCount; i++)
{
    enemySpawned[i] = false;
    enemyAlive[i] = false;
}
for (int i = 0; i < insectCount; i++)
{
    insectAlive[i] = false;
}
// RESET WEAPONS FOR LEVEL 2
if (currentLevel == 2)
{
    if (currentLevel == 2)
{
    for (int i = 0; i < warriorCount; i++)
    {
        warriorScreen[i] = rand() % numScreens;
        warriorSprite[i].setTexture(warriorTexture);
        warriorSprite[i].setScale(0.25f, 0.25f);
        warriorAlive[i] = true;
        bool found = findCrawlerPlatform(
            levelScreens[warriorScreen[i]], height, width,
            cell_size, warriorWidth, warriorHeight,
            warrior_x[i], warrior_y[i]);
        if (!found)
        {
            warriorAlive[i] = false;
        }
        warriorDirection[i] = (i % 2 == 0) ? 1 : -1;
        warriorShielding[i] = (i % 2 != 0);
        warriorActionClock[i].restart();
    }
}
}
 selectedWeapon = 1;  // Select Laser Whip by default
        // Reset weapon animations
        attacking = false;
        attackFrame = 0;
        airAttack = false;
        whipHitDone = false;
        gunAttacking = false;
        gunFrame = 0;
        bulletShotDone = false;
        grenadeAttacking = false;
        grenadeFrame = 0;
        grenadeThrownDone = false;
        // Reset weapon ammunition
        bulletsLeft = 10;
        grenadesLeft = 3;
	  
	 // RESET PLAYER HEALTH
        playerHealth = 10000.0f;
        // Remove any projectiles left from Level 1
        bulletActive = false;
        grenadeProjectileActive = false;
        grenadeExploding = false;
bullet_x = 0;
bullet_y = 0;
grenade_x = 0;
grenade_y = 0;
grenade_velocityX = 0;
grenade_velocityY = 0;
        // Reset attack input
        attackKeyWasPressed = false;
        // Reset weapon icons
        laserimg1Sprite.setTexture(laserimg);
        gunimg1Sprite.setTexture(gunimg1);
        Grenadeimg1Sprite.setTexture(Grenadeimg1);
	 // RESET HEALTH REGENERATION POWER-UPS FOR LEVEL 2
for (int i = 0; i < numScreens; i++)
{
    healthRegenerationVisible[i] = false;
    healthRegenerationSpawnClock[i].restart();
}
        currentScreen = 0;
        // RESET PLAYER POSITION
        player_x = 100;
        player_y = 60;
        velocityY = 0;
        onGround = false;
        onLadder = false;
        levelIntroScreen = false;
    }
    continue;
}
if (spawnLevel3Enemies)
{
    // SPAWN TRIBAL WARRIORS
    for (int i = 0; i < warriorCount; i++)
    {
        warriorScreen[i] = i % numScreens;
        warriorSprite[i].setTexture(warriorTexture);
        warriorSprite[i].setScale(0.25f, 0.25f);
        warriorAlive[i] = true;
        bool found = findCrawlerPlatform(
            levelScreens[warriorScreen[i]], height, width,
            cell_size, warriorWidth, warriorHeight,
            warrior_x[i], warrior_y[i]);
        if (!found)
        {
            warriorAlive[i] = false;
        }
        warriorDirection[i] = (i % 2 == 0) ? 1 : -1;
        warriorShielding[i] = (i % 2 != 0);
        warriorActionClock[i].restart();
    }
    // SPAWN LEOPARDS
    for (int i = 0; i < leopardCount; i++)
    {
        leopardSprite[i].setTexture(leopardTexture);
        leopardSprite[i].setScale(0.25f, 0.25f);
        leopardAlive[i] = true;
        bool found = findRandomLeopardPlatform(
            levelScreens[leopardScreen[i]],
            height, width, cell_size,
            leopardWidth, leopard_x[i], leopard_y[i]);
        leopardGroundY[i] = leopard_y[i];
        if (!found)
        {
            leopardAlive[i] = false;
        }
        leopardJumping[i] = false;
        leopardJumpVelocity[i] = 0;
        leopardJumpVelocityX[i] = 0;
        leopardJumpClock[i].restart();
    }
    // SPAWN FLYING INSECTS
    for (int i = 0; i < insectCount; i++)
    {
        insectAlive[i] = true;
        insectScreen[i] = i % numScreens;
        insect_x[i] = 200.0f + (i % 3) * 250.0f;
        insect_start_x[i] = 100.0f;
        insect_end_x[i] = 950.0f;
        insect_base_y[i] = 5.0f * cell_size;
        insect_y[i] = insect_base_y[i];
        insect_hover_offset[i] = 0;
        insect_hover_dir[i] = 1;
        insect_speed[i] = 3.0f;
        insectSprite[i].setTexture(insect1);
        insectSprite[i].setScale(3.0f, 2.8f);
        insectClock[i].restart();
    }
    // SPAWN BLUE JUMPING ENEMIES
    for (int i = 0; i < enemyCount; i++)
    {
        enemyScreen[i] = i;
        enemy_x[i] = 250.0f;
        enemy_y[i] = 100.0f;
        enemy_velocityY[i] = 0;
        enemyOnGround[i] = false;
        enemyAlive[i] = true;
        enemySpawned[i] = true;
        enemy_speed[i] = 2.0f;
        blueEnemySprite[i].setTexture(enemy1);
        blueEnemySprite[i].setScale(0.2f, 0.2f);
    }
    // SPAWN LEAPING FISH
    for (int i = 0; i < fishCount; i++)
    {
        fishScreen[i] = i % numScreens;
        fireballActive[i] = false;
        fishJumping[i] = false;
        fishVelocityY[i] = 0;
        bool found = findRandomFishPlatform(
            levelScreens[fishScreen[i]], height, width,
            cell_size, fishWidth, fishHeight,
            fish_x[i], fish_y[i]);
        fishBaseY[i] = fish_y[i];
        fishAlive[i] = found;
        fishJumpClock[i].restart();
    }
    // STOP LEVEL 1 TIMED ENEMY SPAWNING
    nextEnemy = enemyCount;
    spawnClock.restart();
    spawnLevel3Enemies = false;
}

// WEAPON SELECTION
if (!attacking && !gunAttacking && !grenadeAttacking)
{ if (Keyboard::isKeyPressed(Keyboard::Num1)){
 selectedWeapon = 1;
laserimg1Sprite.setTexture(laserimg);
    gunimg1Sprite.setTexture(gunimg1);
    Grenadeimg1Sprite.setTexture(Grenadeimg1);
   }
   else if (Keyboard::isKeyPressed(Keyboard::Num2)){
 selectedWeapon = 2;
laserimg1Sprite.setTexture(laserimg1);
    gunimg1Sprite.setTexture(gunimg);
    Grenadeimg1Sprite.setTexture(Grenadeimg1);	
   }
   else if (Keyboard::isKeyPressed(Keyboard::Num3)){
 selectedWeapon = 3;
laserimg1Sprite.setTexture(laserimg1);
    gunimg1Sprite.setTexture(gunimg1);
    Grenadeimg1Sprite.setTexture(Grenadeimg);
   }
}
// WEAPON ATTACK
bool attackKey = Keyboard::isKeyPressed(Keyboard::Z);
if (attackKey && !attackKeyWasPressed &&
   !attacking && !gunAttacking && !grenadeAttacking)
{attackDirection = playerDirection;
   // LASER WHIP
   if (selectedWeapon == 1 && !attacking) {
       attacking = true;
       attackFrame = 0;
       attackClock.restart();
if (onGround == false)
           airAttack = true;
       else
           airAttack = false;  }
   // GUN
   else if (selectedWeapon == 2 && !gunAttacking && bulletsLeft>0){
 gunAttacking = true;
       gunFrame = 0;
       gunClock.restart();
	bulletShotDone=false;
   }
   // GRENADE
   else if (selectedWeapon == 3 && !grenadeAttacking && grenadesLeft>0){
       grenadeAttacking = true;
       grenadeFrame = 0;
       grenadeClock.restart();
	grenadeThrownDone=false;
   }
}
// GUN ANIMATION
if (gunAttacking)
{  if (gunClock.getElapsedTime().asSeconds() >= 0.10) {
       gunFrame++;
       gunClock.restart();
   }
   if (gunFrame >= 3){
       gunAttacking = false;
       gunFrame = 0;
   }
}
// GRENADE ANIMATION
if (grenadeAttacking){
   if (grenadeClock.getElapsedTime().asSeconds() >= 0.10){
       grenadeFrame++;
       grenadeClock.restart();
   }
   if (grenadeFrame >= 3){
       grenadeAttacking = false;
       grenadeFrame = 0;
   }
}
// SHOOT BULLET ONCE DURING GUN ANIMATION
if (gunAttacking && gunFrame == 1 && !bulletShotDone){
    shootBullet(bulletSprite, bulletActive,
        bullet_x, bullet_y,
        bulletDirection, bulletScreen,
        player_x, player_y, PlayerWidth,
        PlayerHeight, playerDirection, currentScreen);
   bulletsLeft--;
    bulletShotDone = true;}
// THROW GRENADE ONCE DURING GRENADE ANIMATION
if (grenadeAttacking && grenadeFrame == 1 && !grenadeThrownDone){
   throwGrenade(grenadeSprite, grenadeProjectile1,
    grenadeProjectileActive, grenadeExploding,
    grenade_x, grenade_y,
    grenade_velocityX, grenade_velocityY,
    grenadeDirection, grenadeScreen,
    player_x, player_y, PlayerWidth,
    PlayerHeight, playerDirection, currentScreen);
   grenadesLeft--;
    grenadeThrownDone = true;
}
whipHitDone = false;
attackKeyWasPressed = attackKey;
// Ladder detection and climbing
bool touchingLadder = isOnLadder(levelScreens[currentScreen],   player_x, player_y,   PlayerWidth, PlayerHeight, cell_size, height, width);
// Enter or leave the ladder
if (touchingLadder &&
!Keyboard::isKeyPressed(Keyboard::Left) &&!Keyboard::isKeyPressed(Keyboard::Right)){
   onLadder = true;}
else{
   onLadder = false;}
// Climb up
if (onLadder && Keyboard::isKeyPressed(Keyboard::W) && player_y > 0){
   player_y = player_y - 3;}
// Climb down
if (onLadder && Keyboard::isKeyPressed(Keyboard::S)){
   player_y = player_y + 3;}
// Stop gravity while attached to ladder
if (onLadder){
   velocityY = 0;
   onGround = false;}
 
// LEVEL 1 AND LEVEL 2 TRANSITIONS
if ((currentLevel == 1 || currentLevel == 2) &&
currentScreen == numScreens - 1 &&
onLadder &&
Keyboard::isKeyPressed(Keyboard::S))
{
if (player_y + PlayerHeight >= height * cell_size - 10)
{
    nextLevel = currentLevel + 1;
    if (nextLevel == 2)
        levelTitle.setString("LEVEL 2\n\nPress ENTER to continue");
    else
        levelTitle.setString("LEVEL 3\n\nPress ENTER to continue");
    levelIntroScreen = true;
}
}
// LEVEL 3: MOVE FROM SCREEN 4 TO SCREEN 5
if (currentLevel == 3 &&
currentScreen == 3 &&
onLadder &&
Keyboard::isKeyPressed(Keyboard::W) &&
player_y <= 3)
{
currentScreen = 4;
player_x = 2 * cell_size + cell_size / 2 - PlayerWidth / 2;
player_y = 0;
velocityY = 0;
}
// Player movement
// Player movement
if (!onLadder && !crackFalling){
   if (onGround && Keyboard::isKeyPressed(Keyboard::Down)){
       if (Keyboard::isKeyPressed(Keyboard::Right)){
           playerDirection = 1;
           moveright(player_x);
           if (!attacking){
               crouch_run_right(PlayerSprite,
                   crouch1, crouch2, crouch3, crouch4,
                   crouchClock, crouchFrame, PlayerSpriteHeight);}}
       else if (Keyboard::isKeyPressed(Keyboard::Left)){
           playerDirection = -1;
           moveleft(player_x);
           if (!attacking){
               crouch_run_left(PlayerSprite,
                   crouchleft1, crouchleft2, crouchleft3, crouchleft4,
                   crouchClock, crouchFrame, PlayerSpriteHeight);}}
       else if (!attacking){
           if (playerDirection == 1){
               PlayerSprite.setTexture(duckRight, true);
           }
           else{
               PlayerSprite.setTexture(duckLeft, true);
           }
           PlayerSpriteHeight = 25;
           PlayerSprite.setScale(3, 2.8);}}
   else{
       if (Keyboard::isKeyPressed(Keyboard::Right)){
           playerDirection = 1;
           moveright(player_x);
           if (!attacking){running_right(PlayerSprite, run1, run2, run3,runningClock, runningFrame, PlayerSpriteHeight);}}
       else if (Keyboard::isKeyPressed(Keyboard::Left)){
           playerDirection = -1;
           moveleft(player_x);
           if (!attacking){
               running_left(PlayerSprite, runleft1, runleft2, runleft3,
                   runningClock, runningFrame, PlayerSpriteHeight);}}
  else if (!attacking){
           PlayerSprite.setTexture(stand, true);
           PlayerSprite.setScale(3, 2.8);
           PlayerSpriteHeight = 34;
           runningFrame = 0;
           runningClock.restart();}}}

bool spacePressed = Keyboard::isKeyPressed(Keyboard::Space);
if (!onLadder && !crackFalling && spacePressed && !spaceWasPressed){
    jump(velocityY, onGround, doubleJumpAvailable);
}
spaceWasPressed = spacePressed;
      // Screen flipping to the right
      if (player_x >= screen_x - PlayerWidth){
          if (currentScreen < numScreens - 1){
              currentScreen = currentScreen + 1;
              player_x = 0;
          }
          else{
              player_x = screen_x - PlayerWidth;
          }
      }
      // Screen flipping to the left
      if (player_x < 0){
          if (currentScreen > 0){
              currentScreen = currentScreen - 1;
              player_x = screen_x - PlayerWidth;
          }
          else{
              player_x = 0;
          }
      }
// COLLECT AMMO REFILL
if(currentLevel==1){
for (int i = 0; i < crawlerCount; i++)
{
    if (ammoDropVisible[i] && currentScreen == crawlerscreen[i])
    {
        if (iscollisionhappen(
            player_x, player_y, PlayerWidth, PlayerHeight,
            ammoDrop_x[i], ammoDrop_y[i],
            ammoDropWidth, ammoDropHeight))
        {
            bulletsLeft++;
            ammoDropVisible[i] = false;
        }
    }
}}
// COLLECT DOUBLE JUMP POWER-UP
if (powerupVisible[currentScreen] &&
    iscollisionhappen(
        player_x, player_y,
        PlayerWidth, PlayerHeight,
        powerup_x[currentScreen], powerup_y[currentScreen],
        powerupWidth, powerupHeight))
{
    powerupVisible[currentScreen] = false;
    doubleJumpAvailable = true;
    powerupClock[currentScreen].restart();
}
// COLLECT TIME DILATION POWER-UP
if (timeDilationVisible[currentScreen] &&
    iscollisionhappen(
        player_x, player_y,
        PlayerWidth, PlayerHeight,
        timeDilation_x[currentScreen],
        timeDilation_y[currentScreen],
        timeDilationWidth, timeDilationHeight))
{
    timeDilationVisible[currentScreen] = false;
    timeDilationActive = true;
    enemySpeedMultiplier = 0.5f;
    timeDilationClock.restart();
    timeDilationPowerupClock[currentScreen].restart();
}
// COLLECT HEALTH REGENERATION POWER-UP
if (healthRegenerationVisible[currentScreen] &&
    iscollisionhappen(
        player_x, player_y,
        PlayerWidth, PlayerHeight,
        healthRegeneration_x[currentScreen],
        healthRegeneration_y[currentScreen],
        healthRegenerationWidth,
        healthRegenerationHeight))
{
    healthRegenerationVisible[currentScreen] = false;
	healthRegenerationVisibleClock[currentScreen].restart();
    // RESTORE HEALTH TO 100
playerHealth = 10000.0f;
healthRestoredClock.restart();
    // ACTIVATE 75% DAMAGE REDUCTION
    healthRegenerationActive = true;
    healthRegenerationClock.restart();
}
// TIME DILATION TIMER
if (timeDilationActive)
{
    if (timeDilationClock.getElapsedTime().asSeconds() >= 7.0f)
    {
        timeDilationActive = false;
        enemySpeedMultiplier = 1.0f;
    }
}
// HEALTH REGENERATION TIMER
if (healthRegenerationActive)
{
    if (healthRegenerationClock.getElapsedTime().asSeconds() >= 4.0f)
    {
        healthRegenerationActive = false;
    }
}
// Spawn Blue Enemies
if (currentLevel==1 && nextEnemy < enemyCount && spawnClock.getElapsedTime().asSeconds() >= nextSpawnTime){
  int amount = 1;
  if (rand() % 3 == 0){
      amount = 2;
  }
  for (int i = 0; i < amount && nextEnemy < enemyCount; i++){
      int id = spawnOrder[nextEnemy];
      enemySpawned[id] = true;
      nextEnemy++;
  }
  spawnClock.restart();
 nextSpawnTime = 3 + rand() % 5;
}
// UPDATE POWER-UPS ON ALL SCREENS
for (int i = 0; i < numScreens; i++)
{
    // Remove power-up after 7 seconds
    if (powerupVisible[i] &&
        powerupClock[i].getElapsedTime().asSeconds() >= 7.0)
    {
        powerupVisible[i] = false;
        powerupClock[i].restart();
    }
    // Respawn after 4 seconds
    if (!powerupVisible[i] &&
        powerupClock[i].getElapsedTime().asSeconds() >= 4.0)
    {
        bool found = findRandomPowerupPlatform(
            levelScreens[i], height, width,
            cell_size, powerupWidth, powerupHeight,
            powerup_x[i], powerup_y[i]);
        if (found)
        {
            powerupVisible[i] = true;
            doubleJumpSprite[i].setPosition(
                powerup_x[i], powerup_y[i]);
        }
        powerupClock[i].restart();
    }
}
// UPDATE TIME DILATION POWER-UPS ON ALL SCREENS
for (int i = 0; i < numScreens; i++)
{
    // Remove power-up after 7 seconds if not collected
    if (timeDilationVisible[i] &&
        timeDilationPowerupClock[i].getElapsedTime().asSeconds() >= 7.0f)
    {
        timeDilationVisible[i] = false;
        timeDilationPowerupClock[i].restart();
    }
    // Respawn after 4 seconds
    if (!timeDilationVisible[i] &&
        timeDilationPowerupClock[i].getElapsedTime().asSeconds() >= 4.0f)
    {
        bool found = findRandomPowerupPlatform(
            levelScreens[i], height, width,
            cell_size, timeDilationWidth, timeDilationHeight,
            timeDilation_x[i], timeDilation_y[i]);
        if (found)
        {
            timeDilationVisible[i] = true;
            timeDilationSprite[i].setPosition(
                timeDilation_x[i], timeDilation_y[i]);
        }
        timeDilationPowerupClock[i].restart();
    }
}
// UPDATE HEALTH REGENERATION POWER-UPS ON ALL SCREENS
for (int i = 0; i < numScreens; i++)
{
    // DISAPPEAR AFTER 6 SECONDS IF NOT COLLECTED
    if (healthRegenerationVisible[i] &&
        healthRegenerationVisibleClock[i].getElapsedTime().asSeconds() >= 6.0f)
    {
        healthRegenerationVisible[i] = false;
    }
    // SPAWN AFTER EVERY 25 SECONDS
    if (!healthRegenerationVisible[i] &&
        healthRegenerationSpawnClock[i].getElapsedTime().asSeconds() >= 25.0f)
    {
        bool found = findRandomPowerupPlatform(
            levelScreens[i], height, width,
            cell_size,
            healthRegenerationWidth,
            healthRegenerationHeight,
            healthRegeneration_x[i],
            healthRegeneration_y[i]);
        if (found)
        {
            healthRegenerationVisible[i] = true;
            healthRegenerationSprite[i].setPosition(
                healthRegeneration_x[i],
                healthRegeneration_y[i]);
            healthRegenerationVisibleClock[i].restart();
        }
        healthRegenerationSpawnClock[i].restart();
    }
}
// Check if Hart is touching any enemy
bool touchingEnemy = false;
// CONTROL ENEMY SPEED DURING TIME DILATION
if (timeDilationActive)
{
    enemySlowFrame++;
    if (enemySlowFrame >= (int)(1.0f / enemySpeedMultiplier))
    {
        enemySlowFrame = 0;
        updateEnemiesThisFrame = true;
    }
    else
    {
        updateEnemiesThisFrame = false;
    }
}
else
{
    updateEnemiesThisFrame = true;
    enemySlowFrame = 0;
}
// Update Crawlers
if(currentLevel==1){
for (int i = 0; i < crawlerCount; i++)
{
    if (crawleralive[i] && currentScreen == crawlerscreen[i])
    {
        // Slow crawler movement and animation during Time Dilation
        if (updateEnemiesThisFrame)
        {
            crawler(levelScreens[currentScreen],
                crawler_x[i], crawler_y[i],
                crawlerspeed[i], crawlerwidth, crawlerheight,
                cell_size, height, width,
                crawlerSprite[i], crawler1, crawlerdown,
                crawlerTime[i], crawlerAnimationFrame[i],screen_x);
        }
        // LASER WHIP HIT DETECTION
        if (attacking && attackFrame >= 1 &&
            attackFrame <= 3 && !whipHitDone)
        {
            float whip_x;
            float whip_y = player_y + 15;
            int whip_width = 90;
            int whip_height = 70;
            if (attackDirection == 1)
                whip_x = player_x + PlayerWidth;
            else
                whip_x = player_x - whip_width;
            if (iscollisionhappen(
    whip_x, whip_y, whip_width, whip_height,
    crawler_x[i], crawler_y[i],
    crawlerwidth, crawlerheight))
{
    // DROP AMMO REFILL
    if (!crawlerAmmoDropped[i])
    {
        ammoDrop_x[i] = crawler_x[i];
        ammoDrop_y[i] = crawler_y[i];
        ammoDropSprite[i].setPosition(ammoDrop_x[i], ammoDrop_y[i]);
        ammoDropVisible[i] = true;
        crawlerAmmoDropped[i] = true;
    }
    crawleralive[i] = false;
    whipHitDone = true;
}
        }
        // PLAYER AND CRAWLER CONTACT
        if (crawleralive[i] &&
            iscollisionhappen(
                player_x, player_y, PlayerWidth, PlayerHeight,
                crawler_x[i], crawler_y[i],
                crawlerwidth, crawlerheight))
        {
            touchingEnemy = true;
        }
    }
}
} // Close Level 1 enemy condition
if (currentLevel == 1 || currentLevel == 3)
{
// Update Blue Jumping Enemies
for (int i = 0; i < enemyCount; i++)
{
    if (enemySpawned[i] && enemyAlive[i] &&
        currentScreen == enemyScreen[i])
    {
        // Slow enemy movement and jumping during Time Dilation
        if (updateEnemiesThisFrame)
        {
            blue_enemy_move(enemy_x[i], player_x, enemy_speed[i]);
            blue_enemy_gravity(levelScreens[currentScreen],
                enemy_y[i], enemy_velocityY[i],
                enemyOnGround[i], gravity, terminal_Velocity,
                enemy_x[i], enemyWidth, enemyHeight,
                cell_size, height, width,
                blueEnemySprite[i], enemy1, enemy2);
            if (player_x < enemy_x[i])
            {
                blueEnemySprite[i].setScale(-0.2, 0.2);
                blueEnemySprite[i].setPosition(
                    enemy_x[i] + enemyWidth, enemy_y[i]);
            }
            else
            {
                blueEnemySprite[i].setScale(0.2, 0.2);
                blueEnemySprite[i].setPosition(
                    enemy_x[i], enemy_y[i]);
            }
        }
        // PLAYER AND BLUE ENEMY CONTACT
        if (iscollisionhappen(
            player_x, player_y, PlayerWidth, PlayerHeight,
            enemy_x[i], enemy_y[i], enemyWidth, enemyHeight))
        {
            touchingEnemy = true;
        }
        // LASER WHIP HIT DETECTION
        if (attacking && attackFrame >= 1 &&
            attackFrame <= 3 && !whipHitDone)
        {
            float whip_x;
            float whip_y = player_y + 15;
            int whip_width = 90;
            int whip_height = 90;
            if (attackDirection == 1)
                whip_x = player_x + PlayerWidth;
            else
                whip_x = player_x - whip_width;
            if (iscollisionhappen(
                whip_x, whip_y, whip_width, whip_height,
                enemy_x[i], enemy_y[i],
                enemyWidth, enemyHeight))
            {
                enemyAlive[i] = false;
                whipHitDone = true;
            }
        }
    }
}
// Update Flying Insects
for (int i = 0; i < insectCount; i++){
   if (insectAlive[i] && currentScreen == insectScreen[i]){
        if (updateEnemiesThisFrame){
flying_insect(insect_x[i], insect_y[i],
            insect_start_x[i], insect_end_x[i],
            insect_base_y[i], insect_hover_offset[i],
            insect_hover_dir[i], insect_speed[i],
            insectWidth, insectHeight,
            insectSprite[i], insect1, insect2,
            insectClock[i], insectAnimFrame[i]);
}
        // PLAYER AND FLYING INSECT CONTACT
        if (iscollisionhappen(player_x, player_y, PlayerWidth, PlayerHeight, insect_x[i], insect_y[i],insectWidth, insectHeight)){
touchingEnemy = true;
        }
        // LASER WHIP HIT DETECTION
if (attacking && attackFrame >= 1 &&attackFrame <= 3 && !whipHitDone){
          float whip_x;
           float whip_y = player_y + 15;
           int whip_width = 90;
           int whip_height = 90;
           if (attackDirection == 1)
               whip_x = player_x + PlayerWidth;
           else
               whip_x = player_x - whip_width;
           if (iscollisionhappen(
               whip_x, whip_y,
               whip_width, whip_height,
               insect_x[i], insect_y[i],
               insectWidth, insectHeight)){
               insectAlive[i] = false;
               whipHitDone = true;
           }
       }
   }
}}
if(currentLevel==2){
// UPDATE GREEN SHOOTERS
for (int i = 0; i < greenShooterCount; i++){
    if (greenShooterAlive[i] && currentScreen == greenShooterScreen[i]){
        if (updateEnemiesThisFrame) {
            green_shooter(  greenShooter_x[i],greenShooter_y[i],  greenShooterWidth,   greenShooterHeight, greenShooterSprite[i], greenShooterLeft, greenShooterRight,  greenShooterClock[i],greenShooterShootRight[i], enemyBulletSprite[i],enemyBulletLeft, enemyBulletRight,enemyBulletActive[i],enemyBullet_x[i],enemyBullet_y[i],enemyBulletDirection[i],screen_x);
        }
        // Check whether Quinn touches the shooter.
        if (iscollisionhappen( player_x, player_y, PlayerWidth, PlayerHeight, greenShooter_x[i], greenShooter_y[i], greenShooterWidth, greenShooterHeight)){
            touchingEnemy = true;
        }
        // Check whether Quinn hits the shooter with the Laser Whip.
        if (attacking && attackFrame >= 1 &&attackFrame <= 3 && !whipHitDone) {
            float whip_x;
            float whip_y = player_y + 15;
            int whip_width = 90;
            int whip_height = 70;
            if (attackDirection == 1)
                whip_x = player_x + PlayerWidth;
            else
                whip_x = player_x - whip_width;
 if (iscollisionhappen(whip_x, whip_y, whip_width, whip_height,greenShooter_x[i], greenShooter_y[i],greenShooterWidth, greenShooterHeight)){
                greenShooterAlive[i] = false;
                whipHitDone = true;
            }
        }
        // Check whether a Green Shooter's bullet hits Quinn.
        if (enemyBulletActive[i] && iscollisionhappen(player_x, player_y,PlayerWidth, PlayerHeight,enemyBullet_x[i],enemyBullet_y[i],enemyBulletSprite[i].getGlobalBounds().width,enemyBulletSprite[i].getGlobalBounds().height)){
            touchingEnemy = true;
            enemyBulletActive[i] = false;
        }
    }
}}
// update leopards
for (int i = 0; i < leopardCount; i++){
    if ((currentLevel == 2 || currentLevel == 3) &&
    leopardAlive[i] && currentScreen == leopardScreen[i]){
        if (updateEnemiesThisFrame){
            leopard( leopard_x[i],leopard_y[i],leopardGroundY[i],  player_x,leopardWidth, leopardDirection[i],leopardJumping[i],leopardJumpVelocity[i], leopardJumpVelocityX[i],leopardJumpClock[i],leopardSprite[i]);
        }
        // Check contact with Quinn
        if (iscollisionhappen(player_x,player_y, PlayerWidth, PlayerHeight,leopard_x[i],leopard_y[i],leopardWidth,leopardHeight)){
            touchingEnemy = true;
        }
if (attacking && attackFrame >= 1 && attackFrame <= 3 && !whipHitDone) {
 float whip_x; float whip_y = player_y + 15; int whip_width = 90;
 int whip_height = 70; 
if (attackDirection == 1) whip_x = player_x + PlayerWidth;
 else
 whip_x = player_x - whip_width;
 if (iscollisionhappen( whip_x, whip_y, whip_width, whip_height, leopard_x[i], leopard_y[i], leopardWidth, leopardHeight)) { 
leopardAlive[i] = false; 
whipHitDone = true; } } 
    }
}
if (currentLevel==2 || currentLevel==3){
for (int i = 0; i < warriorCount; i++) { 
if (warriorAlive[i] && currentScreen == warriorScreen[i]) {
 if (updateEnemiesThisFrame) {
 tribal_warrior(levelScreens[currentScreen], warrior_x[i], warrior_y[i], warriorSpeed[i], warriorWidth, warriorHeight, cell_size, height, width, player_x, warriorDirection[i], warriorShielding[i], warriorActionClock[i], warriorSprite[i], screen_x); } 
// Check contact with Quinn (bat/body hit)
 if (iscollisionhappen(player_x, player_y, PlayerWidth, PlayerHeight, warrior_x[i], warrior_y[i], warriorWidth, warriorHeight)) { 
touchingEnemy = true; }
 // Laser Whip hit detection (blocked if the warrior's shield is up!)
 if (attacking && attackFrame >= 1 && attackFrame <= 3 && !whipHitDone) {
 float whip_x; 
float whip_y = player_y + 15; 
int whip_width = 90;
 int whip_height = 70;
 if (attackDirection == 1)
 whip_x = player_x + PlayerWidth;
 else 
whip_x = player_x - whip_width;
 if (iscollisionhappen(whip_x, whip_y, whip_width, whip_height, warrior_x[i], warrior_y[i], warriorWidth, warriorHeight)) { 
if (!warriorShielding[i]) { 
warriorAlive[i] = false; }
 whipHitDone = true; }
 } }
 } }
//leaping fish
if (currentLevel == 3) {
    for (int i = 0; i < fishCount; i++) {
        if (fishAlive[i] && currentScreen == fishScreen[i]) {
            if (updateEnemiesThisFrame) {
                leaping_fish(fish_x[i], fish_y[i], fishBaseY[i], player_x,
                             fishWidth, fishHeight, fishDirection[i],
                             fishJumping[i], fishVelocityY[i],
                             fishJumpClock[i], fishSprite[i],
                             fireballSprite[i], fireballActive[i],
                             fireball_x[i], fireball_y[i],
                             fireballVelX[i], fireballVelY[i], screen_x,screen_y);
            }
            // Check if fish touches Quinn
            if (iscollisionhappen(player_x, player_y, PlayerWidth, PlayerHeight,
                                  fish_x[i], fish_y[i], fishWidth, fishHeight)) {
                touchingEnemy = true;
            }
            // Check if fish fireball hits Quinn
            if (fireballActive[i] &&
                iscollisionhappen(player_x, player_y, PlayerWidth, PlayerHeight,
                                  fireball_x[i], fireball_y[i], fireballWidth, fireballHeight)) {
                touchingEnemy = true;
                fireballActive[i] = false;
            }
        }
    }
}
// UPDATE BULLET
if (bulletActive && currentScreen == bulletScreen){ updateBullet(bulletSprite, bulletActive,bullet_x, bullet_y, bulletDirection,screen_x);
}
// BULLET CAN KILL ONLY FLYING INSECTS
if ((currentLevel == 1 || currentLevel == 3) &&
    bulletActive && currentScreen == bulletScreen){
    for (int i = 0; i < insectCount; i++){
        if (insectAlive[i] && currentScreen == insectScreen[i]){
            if (iscollisionhappen( bullet_x, bullet_y,bulletSprite.getGlobalBounds().width, bulletSprite.getGlobalBounds().height,
  insect_x[i], insect_y[i], insectWidth, insectHeight)){
                insectAlive[i] = false;
                bulletActive = false;
                break;
            }
        }
    }
}
// PLAYER BULLET CAN KILL GREEN SHOOTERS
if ((currentLevel == 2 || currentLevel == 3) &&
    bulletActive && currentScreen == bulletScreen){
    for (int i = 0; i < greenShooterCount; i++){
        if (greenShooterAlive[i] &&currentScreen == greenShooterScreen[i]){
            if (iscollisionhappen( bullet_x, bullet_y,bulletSprite.getGlobalBounds().width,bulletSprite.getGlobalBounds().height,greenShooter_x[i], greenShooter_y[i],greenShooterWidth, greenShooterHeight)){
                greenShooterAlive[i] = false;
                bulletActive = false;
                break;
            }
        }
    }
}
//  BULLET CAN KILL LEOPARDS 
if (currentLevel==2 && bulletActive && currentScreen == bulletScreen){
    for (int i = 0; i < leopardCount; i++){
        if (leopardAlive[i] &&
            currentScreen == leopardScreen[i]){
            if (iscollisionhappen( bullet_x, bullet_y,bulletSprite.getGlobalBounds().width, bulletSprite.getGlobalBounds().height,
leopard_x[i],leopard_y[i],leopardWidth,leopardHeight)){
                leopardAlive[i] = false;
                bulletActive = false;
                break;
            }
        }
    }
}
// BULLET CAN KILL LEAPING FISH 
if (currentLevel == 3 && bulletActive && currentScreen == bulletScreen) {
    for (int i = 0; i < fishCount; i++) {
        if (fishAlive[i] && currentScreen == fishScreen[i]) {
            if (iscollisionhappen(bullet_x, bullet_y,
                                  bulletSprite.getGlobalBounds().width,
                                  bulletSprite.getGlobalBounds().height,
                                  fish_x[i], fish_y[i], fishWidth, fishHeight)) {
                fishAlive[i] = false;
                fireballActive[i] = false;
                bulletActive = false;
                break;
            }
        }
    }
}
// UPDATE GRENADE
if (grenadeProjectileActive && currentScreen == grenadeScreen){
    updateGrenade(grenadeSprite,
        grenadeProjectileActive, grenadeExploding,
        grenade_x, grenade_y,
        grenade_velocityX, grenade_velocityY,
        grenadeExplosionClock, screen_y, screen_x);
}
// GRENADE EXPLODES WHEN IT TOUCHES H BLOCKS
if (grenadeProjectileActive && !grenadeExploding && currentScreen == grenadeScreen){
    for (int i = 0; i < height && !grenadeExploding; i++){
        for (int j = 0; j < width; j++){
            char tile = levelScreens[currentScreen][i][j];
            if (isSolidTile(tile) || tile == 'J' || tile == 'Q') {
                if (iscollisionhappen( grenade_x, grenade_y,grenadeSprite.getGlobalBounds().width, grenadeSprite.getGlobalBounds().height,  j * cell_size, i * cell_size,cell_size, cell_size)){
                    grenadeExploding = true;
                    grenadeSprite.setTexture(grenadeProjectile2, true);
                    grenadeSprite.setScale(3, 2.8);
                    grenadeSprite.setPosition(grenade_x, grenade_y);
                    grenadeExplosionClock.restart();
                    break;
                }
            }
        }
    }
}
// LEVEL 3: WEAPONS DESTROY J AND Q BLOCKS
if (currentLevel == 3){
    // Laser whip
    if (attacking && attackFrame >= 1 && attackFrame <= 3){
        float whip_x;
        if (attackDirection == 1)
            whip_x = player_x + PlayerWidth;
        else
            whip_x = player_x - 90;
        destroyJQ(levelScreens[currentScreen], whip_x, player_y + 15, 90, 70, cell_size, height, width);
    }
    // Bullet (stops when it destroys a block)
    if (bulletActive && currentScreen == bulletScreen){
        if (destroyJQ(levelScreens[currentScreen], bullet_x, bullet_y, bulletSprite.getGlobalBounds().width, bulletSprite.getGlobalBounds().height, cell_size, height, width))
            bulletActive = false;
    }
    // Grenade: destroys blocks it flies through, and everything around it when it explodes
    if (grenadeProjectileActive && currentScreen == grenadeScreen){
        if (grenadeExploding)
            destroyJQ(levelScreens[currentScreen], grenade_x - cell_size, grenade_y - cell_size, 3 * cell_size, 3 * cell_size, cell_size, height, width);
        else
            destroyJQ(levelScreens[currentScreen], grenade_x, grenade_y, grenadeSprite.getGlobalBounds().width, grenadeSprite.getGlobalBounds().height, cell_size, height, width);
    }
}
// GRENADE EXPLOSION CAN KILL ENEMIES ON H BLOCKS
if (currentLevel == 1 && grenadeProjectileActive && grenadeExploding &&currentScreen == grenadeScreen){
    // KILL CRAWLERS STANDING ON H BLOCKS
for (int i = 0; i < crawlerCount; i++)
{
    if (crawleralive[i] && currentScreen == crawlerscreen[i])
    {
        if (standingOnH(levelScreens[currentScreen],
            crawler_x[i], crawler_y[i],
            crawlerwidth, crawlerheight,
            cell_size, height, width))
        {
            // DROP AMMO REFILL
            if (!crawlerAmmoDropped[i])
            {
                ammoDrop_x[i] = crawler_x[i];
                ammoDrop_y[i] = crawler_y[i];
                ammoDropSprite[i].setPosition(ammoDrop_x[i], ammoDrop_y[i]);
                ammoDropVisible[i] = true;
                crawlerAmmoDropped[i] = true;
            }
            crawleralive[i] = false;
        }
    }
}
    // KILL BLUE ENEMIES STANDING ON OR ABOVE H BLOCKS
    for (int i = 0; i < enemyCount; i++){
        if (enemySpawned[i] && enemyAlive[i] &&currentScreen == enemyScreen[i]){
            if (aboveH(levelScreens[currentScreen],enemy_x[i], enemy_y[i], enemyWidth, enemyHeight,  cell_size, height, width)) {
                enemyAlive[i] = false;
            }
        }
    }
}
//  GRENADE EXPLOSION CAN KILL LEAPING FISH
if (currentLevel == 3 && grenadeProjectileActive && grenadeExploding && currentScreen == grenadeScreen) {
    for (int i = 0; i < fishCount; i++) {
        if (fishAlive[i] && currentScreen == fishScreen[i]) {
            if (iscollisionhappen(grenade_x - 70, grenade_y - 70, 140, 140,
                                  fish_x[i], fish_y[i], fishWidth, fishHeight)) {
                fishAlive[i] = false;
                fireballActive[i] = false;
            }
        }
    }
}
// APPLY DAMAGE WHEN HART TOUCHES ANY ENEMY
float damageInterval = 1.0f;
if (timeDilationActive)
{
    damageInterval = 2.0f;
}
if (touchingEnemy && damageClock.getElapsedTime().asSeconds() >= damageInterval){
    float damage = 5.0f;
    if (healthRegenerationActive)
    {
        damage = damage * 0.25f;
    }
    playerHealth = playerHealth - damage;
    if (playerHealth < 0)
        playerHealth = 0;
    damageClock.restart();
    if (playerHealth <= 0){
        cout << "Hart has died!" << endl;
        window.close();
    }
}
window.clear();
display_level(window, levelScreens[currentScreen],
    bgTex, bgSprite,
    blockTexture, blockSprite,
    blockTexture2, blockSprite2,
    yellowTexture, yellowSprite,
    crackTexture, crackSprite,
    shadowTexture, shadowSprite,
    ladderTexture, ladderSprite,
    bgTex2, bgSprite2,
    netblockTexture, netblockSprite,
    greyladderTexture, greyladderSprite,
    greyHTexture, greyHSprite,
    greyVTexture, greyVSprite,
    pinkblockTexture, pinkblockSprite,
    bgL3_1, bgL3Sprite1,
    bgL3_2, bgL3Sprite2,
    L3walkerTexture, L3walkerSprite,
    L3fillTexture, L3fillSprite,
    L3smallblocksTexture, L3smallSprite,
    waterTexture, waterSprite,
    secondfillerTexture, secondfillerSprite,
    secondwalkerTexture, secondwalkerSprite,
    grassTexture, grassSprite,
    lastladderTexture, lastladderSprite,
    vinesTexture, vinesSprite,
    bluewalkerTexture, bluewalkerSprite,
    bluefillerTexture, bluefillerSprite,
    currentLevel, currentScreen,
    height, width, cell_size);

if (!onLadder && !crackFalling){
    player_gravity(levelScreens[currentScreen], offset_y, velocityY,
        onGround, gravity, terminal_Velocity, player_x, player_y,
        cell_size, PlayerHeight, PlayerWidth, height, width);
}
      
// CHECK IF HART LANDED ON A CRACK BLOCK
if (!crackFalling && onGround){
    int row = (int)(player_y + PlayerHeight) / cell_size;
    int left_col = (int)player_x / cell_size;
    int right_col = (int)(player_x + PlayerWidth) / cell_size;
    int touchedCol = -1;
    if (row >= 0 && row < height){
        for (int j = left_col; j <= right_col; j++){
            if (j >= 0 && j < width && levelScreens[currentScreen][row][j] == 'C'){
                touchedCol = j;
                break;
            }
        }
    }
    if (touchedCol != -1){
    // health lose on crack
float damage = 5.0f;
if (healthRegenerationActive)
{
    damage = damage * 0.25f;
}
playerHealth = playerHealth - damage;
if (playerHealth < 0)
    playerHealth = 0;
    // damage vlock restart and flashing
    damageClock.restart();
    if (playerHealth <= 0){
        cout << "Hart has died!" << endl;
        window.close();
    }
    crackRow = row;
    crackStartCol = touchedCol;
        crackEndCol = touchedCol;
        // find crack block
        while (crackStartCol > 0 && levelScreens[currentScreen][row][crackStartCol - 1] == 'C'){
            crackStartCol--;
        }
        while (crackEndCol < width - 1 && levelScreens[currentScreen][row][crackEndCol + 1] == 'C'){
            crackEndCol++;
        }
        // REMOVE CRACK BLOCKS FROM MAP
        for (int j = crackStartCol; j <= crackEndCol; j++){
		if(currentLevel==1){
            levelScreens[currentScreen][row][j] = '.';}
        }
        crackOffset = 0;
        crackFalling = true;
        onGround = false;
        velocityY = 0;
    }
}
// CRACK BLOCKS AND HART FALL TOGETHER
if (crackFalling){
    crackOffset += 3;
    player_y += 3;
    if (crackOffset >= 45){
        crackFalling = false;
        velocityY = -18;
        onGround = false;
    }
}
// DRAW FALLING CRACK BLOCKS
if (crackFalling){
    for (int j = crackStartCol; j <= crackEndCol; j++){
        crackSprite.setPosition(
            j * cell_size,
            crackRow * cell_size + crackOffset
        );
        window.draw(crackSprite);
    }
}
// CLOSE GAME IF HART FALLS INTO A PIT
if (player_y > screen_y){
    cout << "Hart has fallen into a pit!" << endl;
    window.close();
    continue;
}
          if (!onGround && !onLadder && !attacking){
              if (Keyboard::isKeyPressed(Keyboard::Left)){
                  PlayerSprite.setTexture(jumpleft);
              }
              else{
                  PlayerSprite.setTexture(jumper);}
              PlayerSpriteHeight = 34;
              PlayerSprite.setScale(3, 2.8);
              PlayerSprite.setTextureRect(IntRect(0, 0, 18, 34));}
// Ladder climbing animation
if (onLadder){
   // Change animation frame every 0.15 seconds
   if (Keyboard::isKeyPressed(Keyboard::W) || Keyboard::isKeyPressed(Keyboard::S)){
       if (ladderClock.getElapsedTime().asSeconds() >= 0.15){
           ladderFrame++;
           if (ladderFrame > 1)
               ladderFrame = 0;
           ladderClock.restart();
       }
   }
   else{
       ladderFrame = 0;
   }
   // Select ladder animation frame
   if (ladderFrame == 0){
       PlayerSprite.setTexture(ladderClimb1, true);
       PlayerSprite.setScale(0.65, 0.65);
   }
   else{
       PlayerSprite.setTexture(ladderClimb2, true);
       PlayerSprite.setScale(0.65, 0.65);
   }
   // Mirror sprite when facing left
   if (playerDirection == 1){
       PlayerSprite.setScale(0.65, 0.65);
   }
   else{
       PlayerSprite.setScale(-0.65, 0.65);
   }
}
         if (attacking)
{laser_whip(PlayerSprite,slash1, slash2, slash3, slash4, slash5, slashl1, slashl2, slashl3, slashl4, slashl5,attackClock, attackFrame,
       attackDirection, PlayerSpriteHeight, attacking);
   if (!attacking){
       airAttack = false;
   }
}
// GUN ANIMATION ON PLAYER
if (gunAttacking){
   if (gunFrame == 0){
       PlayerSprite.setTexture(gun1, true);
       PlayerSpriteHeight = gun1.getSize().y;
   }
   else if (gunFrame == 1){
       PlayerSprite.setTexture(gun2, true);
       PlayerSpriteHeight = gun2.getSize().y;
   }
   else if (gunFrame == 2){
       PlayerSprite.setTexture(gun3, true);
       PlayerSpriteHeight = gun3.getSize().y;
   }
   if (playerDirection == 1){
       PlayerSprite.setScale(3, 2.8);
   }
   else{
       PlayerSprite.setScale(-3, 2.8);
   }}
// GRENADE ANIMATION ON PLAYER
if (grenadeAttacking){
  if (grenadeFrame == 0){
      PlayerSprite.setTexture(grenade1, true);
      PlayerSpriteHeight = grenade1.getSize().y;
  }
  else if (grenadeFrame == 1){
      PlayerSprite.setTexture(grenade2, true);
      PlayerSpriteHeight = grenade2.getSize().y;
  }
  else if (grenadeFrame == 2){
      PlayerSprite.setTexture(grenade3, true);
      PlayerSpriteHeight = grenade3.getSize().y;
  }
  if (playerDirection == 1){
      PlayerSprite.setScale(3, 2.8);}
  else{
 PlayerSprite.setScale(-3, 2.8);}}      
// Set player position
if (onLadder){
   if (playerDirection == 1){
       if (ladderFrame == 0){
           PlayerSprite.setPosition(player_x,
               player_y + PlayerHeight - 80.6);}
       else{
           PlayerSprite.setPosition(player_x,
               player_y + PlayerHeight - 86.45);}}
   else{
       if (ladderFrame == 0){
           PlayerSprite.setPosition(player_x + PlayerWidth,
               player_y + PlayerHeight - 80.6);}
else{
           PlayerSprite.setPosition(player_x + PlayerWidth,
               player_y + PlayerHeight - 86.45);}}}
else{
   PlayerSprite.setPosition(player_x,
       player_y + PlayerHeight - PlayerSpriteHeight * 2.8);}
window.draw(PlayerSprite);
// DRAW AMMO REFILLS
if(currentLevel==1){
for (int i = 0; i < crawlerCount; i++)
{
    if (ammoDropVisible[i] && currentScreen == crawlerscreen[i])
    {
        window.draw(ammoDropSprite[i]);
    }
}}
if(currentLevel==1){
// Draw Crawlers
for (int i = 0; i < crawlerCount; i++)
{if (crawleralive[i] && currentScreen == crawlerscreen[i]){
     window.draw(crawlerSprite[i]);}}
// Draw Blue Enemies
for (int i = 0; i < enemyCount; i++)
{
  if (enemySpawned[i] && enemyAlive[i] && currentScreen == enemyScreen[i]){
      window.draw(blueEnemySprite[i]);}}
// Draw Flying Insects
for (int i = 0; i < insectCount; i++){
   if (insectAlive[i] && currentScreen == insectScreen[i]){
   window.draw(insectSprite[i]);
   }}
}
//draw level 3 enemies
if (currentLevel == 3)
{
    // Draw 5 Blue Jumping Enemies
    for (int i = 0; i < enemyCount; i++)
    {
        if (enemySpawned[i] && enemyAlive[i] &&
            currentScreen == enemyScreen[i])
        {
            window.draw(blueEnemySprite[i]);
        }
    }
    // Draw 7 flying insects
    for (int i = 0; i < insectCount; i++)
    {
        if (insectAlive[i] && currentScreen == insectScreen[i])
        {
            window.draw(insectSprite[i]);
        }
    }
}
// draw green shooters
if(currentLevel==2){
for (int i = 0; i < greenShooterCount; i++){
    if (greenShooterAlive[i] &&currentScreen == greenShooterScreen[i]){window.draw(greenShooterSprite[i]);
    }
    if (enemyBulletActive[i] && currentScreen == greenShooterScreen[i]){
        window.draw(enemyBulletSprite[i]);
    }
}
// draw leopards
for (int i = 0; i < leopardCount; i++){
    if (leopardAlive[i] &&currentScreen == leopardScreen[i]){
        window.draw(leopardSprite[i]);
    }
}
if (currentLevel == 2 || currentLevel == 3){
for (int i = 0; i < warriorCount; i++) {
 if (warriorAlive[i] && currentScreen == warriorScreen[i]) { 
window.draw(warriorSprite[i]); } } }}
// draw warriors adn lepoards
if (currentLevel == 3)
{
   
    for (int i = 0; i < leopardCount; i++)
    {
        if (leopardAlive[i] &&
            currentScreen == leopardScreen[i])
        {
            window.draw(leopardSprite[i]);
        }
    }
 
    for (int i = 0; i < warriorCount; i++)
    {
        if (warriorAlive[i] &&
            currentScreen == warriorScreen[i])
        {
            window.draw(warriorSprite[i]);
        }
    }
}
// fish n fireball
if (currentLevel == 3) {
    for (int i = 0; i < fishCount; i++) {
        if (fishAlive[i] && currentScreen == fishScreen[i]) {
            window.draw(fishSprite[i]);
            if (fireballActive[i]) {
                window.draw(fireballSprite[i]);
            }
        }
    }
}
// double jump
if (powerupVisible[currentScreen])
{
    window.draw(doubleJumpSprite[currentScreen]);
}
// time dilation
if (timeDilationVisible[currentScreen])
{
    window.draw(timeDilationSprite[currentScreen]);
}
// health generation
if (healthRegenerationVisible[currentScreen])
{
    window.draw(healthRegenerationSprite[currentScreen]);
}
// draw bullet
if (bulletActive && currentScreen == bulletScreen){
    window.draw(bulletSprite);
}
// draw grenade
if (grenadeProjectileActive && currentScreen == grenadeScreen){
    window.draw(grenadeSprite);
}
// Update health bar
HealthBar(healthBar, playerHealth);
if (healthRestoredClock.getElapsedTime().asSeconds() < 1.0f){
    healthBar.setFillColor(Color::Green);
}
else if (damageClock.getElapsedTime().asSeconds() < 0.2){
    healthBar.setFillColor(Color::Red);
}
else{
    healthBar.setFillColor(Color::Yellow);
}
window.draw(healthLabel);
window.draw(healthBar);
window.draw(laserimg1Sprite);
window.draw(gunimg1Sprite);
window.draw(Grenadeimg1Sprite);
setNumberText(gunAmmoText, bulletsLeft);
setNumberText(grenadeAmmoText, grenadesLeft);
window.draw(laserAmmoText);
window.draw(gunAmmoText);
window.draw(grenadeAmmoText);
window.display();
}
  // Stopping music and deleting 3D level array
  lvlMusic.stop();
  for (int s = 0; s < numScreens; s += 1){
      for (int i = 0; i < height; i += 1){
          delete[] levelScreens[s][i];
      }
      delete[] levelScreens[s];}
  delete[] levelScreens;
  levelScreens = nullptr;
  return 0;
}

