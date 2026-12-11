#include "UI/gameScene.h"

gameScene initialize_game_scene(Texture2D atlas, Rectangle borderRect,Rectangle innerRect, sprite borderHealthBar, Rectangle innerHealthBar, sprite bannerIconSprite, sprite lifeSprite, sprite bombSprite, sprite scoreSprite,sprite difficultySprite,animation difficultyAnimation, int numLives, int health)
{
    gameScene gameSceneUI = {
        .borderRect = borderRect,
        .innerRect = innerRect,
        .livesSprite = lifeSprite,
        .health = health,
        .bannerIconSprite = bannerIconSprite,
        .healthBarBorder = borderHealthBar,
        .healthBarInner = innerHealthBar,
        .numLives = numLives,
        .atlas = atlas,
        .bombSprite = bombSprite,
        .scoreSprite = scoreSprite,
        .difficultySprite = difficultySprite,
        .difficultyAnim = difficultyAnimation
    };
    gameSceneUI.scoreSprite.scaledRect = get_scaled_rect(gameSceneUI.scoreSprite.sprite, gameSceneUI.scoreSprite.scale);
    gameSceneUI.bombSprite.scaledRect = get_scaled_rect(gameSceneUI.bombSprite.sprite, gameSceneUI.bombSprite.scale);
    gameSceneUI.difficultySprite.scaledRect = get_scaled_rect(gameSceneUI.difficultySprite.sprite, gameSceneUI.difficultySprite.scale);
    return gameSceneUI;
}

void draw_game_scene(gameScene gameSCN)
{
    // DRAWING BANNER RECTANGLE
            DrawRectangle(gameSCN.innerRect.x,gameSCN.innerRect.y,gameSCN.innerRect.width,gameSCN.innerRect.height,DARKGRAY);
            DrawRectangleLines(gameSCN.borderRect.x,gameSCN.borderRect.y,gameSCN.borderRect.width,gameSCN.borderRect.height,GRAY);

            // DRAWING 1945 ICON
            DrawTextureRec(gameSCN.atlas,gameSCN.bannerIconSprite.sprite,gameSCN.bannerIconSprite.pos,WHITE);

            float hpRatio = 0.0f;
            if (gameSCN.health > 0)
            {
                hpRatio = (float)gameSCN.health / 100.0f;
                if (hpRatio < 0.0f) hpRatio = 0.0f;
                if (hpRatio > 1.0f) hpRatio = 1.0f;
            }

            Rectangle barRect = {
                gameSCN.healthBarInner.x,
                gameSCN.healthBarInner.y,
                300.0f,
                23.0f
            };

            float pad = 2.0f;
            float innerMaxW = barRect.width - (pad * 2.0f);
            float innerH = barRect.height - (pad * 2.0f);
            float currentInnerW = innerMaxW * hpRatio;

            Color fillColor = DARKGREEN;
            if (hpRatio <= 0.25f)      fillColor = RED;
            else if (hpRatio <= 0.5f) fillColor = ORANGE;
            
            Rectangle borderSource = gameSCN.healthBarBorder.sprite;
            Vector2 origin = { 0.0f, 0.0f };
            DrawTexturePro(gameSCN.atlas, borderSource, barRect, origin, 0.0f, WHITE);
            DrawRectangle((int)(barRect.x + pad), (int)(barRect.y + pad), (int)currentInnerW, (int)innerH, fillColor);
            update_scaled_sprite_pos(&gameSCN.scoreSprite,gameSCN.scoreSprite.pos);
            update_scaled_sprite_pos(&gameSCN.difficultySprite,gameSCN.difficultySprite.pos);
            DrawTexturePro(gameSCN.atlas, gameSCN.scoreSprite.sprite, gameSCN.scoreSprite.scaledRect,VectorZero, 0, WHITE);
            DrawTexturePro(gameSCN.atlas, gameSCN.difficultySprite.sprite, gameSCN.difficultySprite.scaledRect,VectorZero, 0, WHITE);
            DrawText(TextFormat("%d",score),gameSCN.scoreSprite.pos.x + gameSCN.scoreSprite.scaledRect.width + 15, gameSCN.scoreSprite.pos.y, 28, YELLOW);
            DrawText(TextFormat("%d",difficultyLevel),gameSCN.difficultySprite.pos.x + gameSCN.difficultySprite.scaledRect.width + 15, gameSCN.difficultySprite.pos.y, 15, YELLOW);
            for(int i = 0; i < lives; i++)
            {
                Vector2 lifePos = {gameSCN.livesSprite.pos.x + 40 * i, gameSCN.livesSprite.pos.y};
                DrawTextureRec(gameSCN.atlas,gameSCN.livesSprite.sprite,lifePos,WHITE);
            }
            float baseBombX = gameSCN.bombSprite.pos.x;
            float baseBombY = gameSCN.bombSprite.pos.y;
            float offset = gameSCN.bombSprite.scaledRect.width / 2;
            for (int i = 0; i < numBombs; i++)
            {
                Vector2 bombPos = { baseBombX + offset * i, baseBombY };
                update_scaled_sprite_pos(&gameSCN.bombSprite, bombPos);
                DrawTexturePro(gameSCN.atlas,gameSCN.bombSprite.sprite,gameSCN.bombSprite.scaledRect,VectorZero,0.0f,WHITE);
            }
}

void update_game_scene(gameScene* gameSCN, float health)
{
    gameSCN->health = health;
}

void animate_difficulty(gameScene* gameSCN)
{
    if (gameSCN->difficultyAnim.maxFrames <= 1 || gameSCN->difficultyAnim.OGframeTime <= 0.0f) return;

    gameSCN->difficultyAnim.frameTime -= deltaTime;
    if (gameSCN->difficultyAnim.frameTime <= 0.0f)
    {
        gameSCN->difficultyAnim.frameTime += gameSCN->difficultyAnim.OGframeTime;
        if (gameSCN->difficultyAnim.frameTime < 0.0f)
        {
            gameSCN->difficultyAnim.frameTime = 0.0f;
        }

        gameSCN->difficultyAnim.currentFrame++;
        if (gameSCN->difficultyAnim.currentFrame >= gameSCN->difficultyAnim.maxFrames)
        {
           gameSCN->difficultyAnim.currentFrame = 0;
        }

        gameSCN->difficultySprite.sprite.x = gameSCN->difficultyAnim.frame.sprite.x;
        if(gameSCN->difficultyAnim.invertAnimation == 0)
            gameSCN->difficultySprite.sprite.y = gameSCN->difficultyAnim.frame.sprite.y + (gameSCN->difficultyAnim.frame.sprite.height * gameSCN->difficultyAnim.currentFrame);
        else
            gameSCN->difficultySprite.sprite.y = gameSCN->difficultyAnim.frame.sprite.y - (gameSCN->difficultyAnim.frame.sprite.height * gameSCN->difficultyAnim.currentFrame);
        gameSCN->difficultySprite.sprite.width = gameSCN->difficultyAnim.frame.sprite.width;
        gameSCN->difficultySprite.sprite.height = gameSCN->difficultyAnim.frame.sprite.height;
    }
}