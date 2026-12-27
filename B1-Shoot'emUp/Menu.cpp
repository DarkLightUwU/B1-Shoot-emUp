#include "Menu.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>

using namespace shmup::game;

bool shmup::game::Menu::isInside(SDL_FRect rect, float x, float y) const
{
	return x >= rect.x && y >= rect.y && x <= rect.x + rect.w && y <= rect.y + rect.h;
}

void shmup::game::Menu::drawStartRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const
{
	SDL_FRect startRect(valueStartRect(windowWidth, windowHeight));

	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &startRect);

	drawCenteredText(renderer, font, "Start", startRect);
}

void shmup::game::Menu::drawExitRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const
{
	SDL_FRect exitRect(valueExitRect(windowWidth, windowHeight));

	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &exitRect);

	drawCenteredText(renderer, font, "Exit", exitRect);
}

void shmup::game::Menu::drawLevelRect(SDL_Renderer* renderer, SDL_Texture* texture, float x, float y, float side) const
{
	SDL_FRect rect{ x, y, side, side };
	SDL_RenderTexture(renderer, texture, nullptr, &rect);
}

// Renders the text to a texture and centres it in the rectangle.
void Menu::drawCenteredText(SDL_Renderer* renderer, TTF_Font* font, const std::string& text, const SDL_FRect& rect) const
{
	SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), 0, SDL_Color{ 255,255,255,255 });

	if (surface == nullptr) return;

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

	if (texture == nullptr) {
		SDL_DestroySurface(surface);
		return;
	}

	float textW = 0.0f;
	float textH = 0.0f;
	SDL_GetTextureSize(texture, &textW, &textH);

	SDL_FRect textRect{ rect.x + (rect.w - textW) / 2.0f, rect.y + (rect.h - textH) / 2.0f, textW, textH };

	SDL_RenderTexture(renderer, texture, nullptr, &textRect);

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);
}

// Three translucent rectangles around the selected level.
void shmup::game::Menu::drawGlow(SDL_Renderer* renderer, const SDL_FRect& rect) const
{
	Uint8 alpha[3] = { 90, 55, 25 };
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	for (int i = 0; i < 3; i++) {
		SDL_FRect glowRect{ rect.x - (i + 1) * 5, rect.y - (i + 1) * 5, rect.w + (i + 1) * 10, rect.h + (i + 1) * 10 };
		SDL_SetRenderDrawColor(renderer, 255, 140, 40, alpha[i]);
		SDL_RenderFillRect(renderer, &glowRect);
	}
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

// Loads every menu texture; stops at the first failure.
Menu::Menu(SDL_Renderer* renderer)
{
	m_levelNames.push_back("The First Step Into the Hole");
	m_levelNames.push_back("The Reawakening of the Core");

	m_mainMenuTexture = loadTexture(renderer, "assets/background/menu/menu.png");

	if (m_mainMenuTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_victoryTexture = loadTexture(renderer, "assets/background/menu/victory.png");
	if (m_victoryTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_gameOverTexture = loadTexture(renderer, "assets/background/menu/gameover.png");
	if (m_gameOverTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_buttonTexture = loadTexture(renderer, "assets/background/menu/button.png");
	if (m_buttonTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_levelMenuTexture = loadTexture(renderer, "assets/background/menu/levelmenu.png");
	if (m_levelMenuTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_level1Texture = loadTexture(renderer, "assets/background/menu/level1_preview.png");
	if (m_level1Texture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_level2Texture = loadTexture(renderer, "assets/background/menu/level2_preview.png");
	if (m_level2Texture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_levelNameTexture = loadTexture(renderer, "assets/background/menu/levelnamebackground.png");
	if (m_levelNameTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}
}

// Destroys the textures.
Menu::~Menu()
{
	if (m_mainMenuTexture != nullptr) {
		SDL_DestroyTexture(m_mainMenuTexture);
		m_mainMenuTexture = nullptr;
	}

	if (m_victoryTexture != nullptr) {
		SDL_DestroyTexture(m_victoryTexture);
		m_victoryTexture = nullptr;
	}

	if (m_gameOverTexture != nullptr) {
		SDL_DestroyTexture(m_gameOverTexture);
		m_gameOverTexture = nullptr;
	}

	if (m_buttonTexture != nullptr) {
		SDL_DestroyTexture(m_buttonTexture);
		m_buttonTexture = nullptr;
	}

	if (m_levelMenuTexture != nullptr) {
		SDL_DestroyTexture(m_levelMenuTexture);
		m_levelMenuTexture = nullptr;
	}

	if (m_level1Texture != nullptr) {
		SDL_DestroyTexture(m_level1Texture);
		m_level1Texture = nullptr;
	}

	if (m_level2Texture != nullptr) {
		SDL_DestroyTexture(m_level2Texture);
		m_level2Texture = nullptr;
	}

	if (m_levelNameTexture != nullptr) {
		SDL_DestroyTexture(m_levelNameTexture);
		m_levelNameTexture = nullptr;
	}

}

// Button rectangles, as fractions of the window size.
SDL_FRect Menu::valueStartRect(float windowWidth, float windowHeight) const
{

	return { windowWidth * 0.4f, windowHeight * 0.55f, windowWidth * 0.2f, windowHeight * 0.1f };

}

SDL_FRect shmup::game::Menu::valueExitRect(float windowWidth, float windowHeight) const
{
	return { windowWidth * 0.4f ,windowHeight * 0.7f ,windowWidth * 0.2f ,windowHeight * 0.1f };
}

SDL_FRect shmup::game::Menu::valueLevel1Rect(float windowWidth, float windowHeight) const
{
	return { windowWidth * 0.23f, windowHeight * 0.32f, windowHeight * 0.34f, windowHeight * 0.34f };
}

SDL_FRect shmup::game::Menu::valueLevel2Rect(float windowWidth, float windowHeight) const
{
	return { windowWidth - windowWidth * 0.23f - windowHeight * 0.34f, windowHeight * 0.32f, windowHeight * 0.34f, windowHeight * 0.34f };
}

SDL_FRect shmup::game::Menu::valueLevelNameRect(float windowWidth, float windowHeight) const
{
	return { (windowWidth - windowWidth * 0.35f) / 2, windowHeight * 0.10f, windowWidth * 0.35f, windowHeight * 0.14f };
}

SDL_FRect shmup::game::Menu::valueLevelStartRect(float windowWidth, float windowHeight) const
{
	return { (windowWidth - windowWidth * 0.2f) / 2, windowHeight * 0.82f, windowWidth * 0.2f, windowHeight * 0.1f };
}

SDL_FRect shmup::game::Menu::valueBackRect(float windowWidth, float windowHeight) const
{
	return { windowWidth * 0.02f, windowHeight * 0.91f,windowWidth * 0.14f, windowHeight * 0.07f };
}

// Background scaled to the window height and centred, then the two buttons.
void Menu::drawMainMenu(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const
{

	if (m_mainMenuTexture == nullptr) {
		return;
	}

	float textureW = 0.0f;
	float textureH = 0.0f;

	SDL_GetTextureSize(m_mainMenuTexture, &textureW, &textureH);

	float ratio = windowHeight / textureH;
	float widthDisplay = textureW * ratio;

	SDL_FRect rect{ (windowWidth - widthDisplay) / 2 ,0.0f ,widthDisplay ,windowHeight };

	SDL_RenderTexture(renderer, m_mainMenuTexture, nullptr, &rect);

	SDL_SetRenderDrawColor(renderer, 72, 72, 72, 255);

	drawStartRect(renderer, font, windowWidth, windowHeight);
	drawExitRect(renderer, font, windowWidth, windowHeight);
}

// Which main-menu button is under the mouse?
MenuState shmup::game::Menu::getButtonAt(float x, float y, float windowWidth, float windowHeight) const
{
	if (isInside(valueStartRect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::Play;
	}

	if (isInside(valueExitRect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::Exit;
	}

	return MenuState::None;
}

// Which level-menu button is under the mouse?
MenuState shmup::game::Menu::getLevelButtonAt(float x, float y, float windowWidth, float windowHeight) const
{
	if (isInside(valueBackRect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::Back;
	}

	if (isInside(valueLevelStartRect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::StartLevel;
	}

	if (isInside(valueLevel1Rect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::SelectLevel1;
	}

	if (isInside(valueLevel2Rect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::SelectLevel2;
	}

	return MenuState::None;
}

SDL_Texture* shmup::game::Menu::loadTexture(SDL_Renderer* renderer, const char* path) const
{
	SDL_Surface* surface = SDL_LoadPNG(path);

	if (surface == nullptr) {
		return nullptr;
	}

	SDL_Texture* texture(SDL_CreateTextureFromSurface(renderer, surface));

	SDL_DestroySurface(surface);

	if (texture == nullptr) {
		return nullptr;
	}

	return texture;
}

// Dark veil, Victory or Game Over image, then the buttons.
void Menu::drawEndMenu(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight, MenuState state) const
{
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 192);
	SDL_FRect victoryBackGround{ 0.0f ,0.0f ,static_cast<float>(windowWidth) ,static_cast<float>(windowHeight) };
	SDL_RenderFillRect(renderer, &victoryBackGround);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);



	if (state == MenuState::GameOver) {
		if (m_gameOverTexture != nullptr) {
			float textureW = 0.0f;
			float textureH = 0.0f;
			SDL_GetTextureSize(m_gameOverTexture, &textureW, &textureH);
			float ratio = (windowHeight * 0.3f) / textureH;
			float widthDisplay = textureW * ratio;
			SDL_FRect rect{ (windowWidth - widthDisplay) / 2 ,windowHeight * 0.15f ,widthDisplay ,textureH * ratio };
			SDL_RenderTexture(renderer, m_gameOverTexture, nullptr, &rect);
		}
	}
	else if (state == MenuState::Victory) {
		if (m_victoryTexture != nullptr) {
			float textureW = 0.0f;
			float textureH = 0.0f;
			SDL_GetTextureSize(m_victoryTexture, &textureW, &textureH);
			float ratio = (windowHeight * 0.3f) / textureH;
			float widthDisplay = textureW * ratio;
			SDL_FRect rect{ (windowWidth - widthDisplay) / 2 ,windowHeight * 0.15f ,widthDisplay ,textureH * ratio };
			SDL_RenderTexture(renderer, m_victoryTexture, nullptr, &rect);
		}
	}

	SDL_SetRenderDrawColor(renderer, 72, 72, 72, 255);

	SDL_FRect startRect(valueStartRect(windowWidth, windowHeight));

	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &startRect);

	drawCenteredText(renderer, font, "Main Menu", startRect);

	drawExitRect(renderer, font, windowWidth, windowHeight);
}

// Level previews with a glow on the selected one, its name, Start and Back.
void shmup::game::Menu::drawLevelMenu(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight, int selectedLevel) const
{
	if (m_levelMenuTexture == nullptr) {
		return;
	}

	float textureW = 0.0f;
	float textureH = 0.0f;

	SDL_GetTextureSize(m_levelMenuTexture, &textureW, &textureH);

	float ratio = windowHeight / textureH;
	float widthDisplay = textureW * ratio;

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_FRect rect{ (windowWidth - widthDisplay) / 2 ,0.0f ,widthDisplay ,windowHeight };
	SDL_RenderTexture(renderer, m_levelMenuTexture, nullptr, &rect);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 192);
	SDL_RenderFillRect(renderer, &rect);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

	SDL_FRect level1Rect(valueLevel1Rect(windowWidth, windowHeight));
	SDL_FRect level2Rect(valueLevel2Rect(windowWidth, windowHeight));

	if (selectedLevel == 1) {
		drawGlow(renderer, level1Rect);
	}
	else if (selectedLevel == 2) {
		drawGlow(renderer, level2Rect);
	}

	drawLevelRect(renderer, m_level1Texture, level1Rect.x, level1Rect.y, level1Rect.w);
	drawLevelRect(renderer, m_level2Texture, level2Rect.x, level2Rect.y, level2Rect.w);

	SDL_FRect levelNameRect(valueLevelNameRect(windowWidth, windowHeight));

	SDL_RenderTexture(renderer, m_levelNameTexture, nullptr, &levelNameRect);

	if (selectedLevel >= 1 && selectedLevel <= static_cast<int>(m_levelNames.size())) {
		drawCenteredText(renderer, font, m_levelNames[selectedLevel - 1], levelNameRect);
	}

	SDL_FRect startRect(valueLevelStartRect(windowWidth, windowHeight));
	SDL_FRect backRect(valueBackRect(windowWidth, windowHeight));

	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &startRect);
	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &backRect);

	drawCenteredText(renderer, font, "Start", startRect);
	drawCenteredText(renderer, font, "Back", backRect);





}
