/*
 * lifeskill.hpp
 *
 *  Created on: Jan 20, 2022
 *      Author: jbolt
 */
#ifndef LIFESKILLS_LIFESKILL_HPP_
#define LIFESKILLS_LIFESKILL_HPP_

#include <windows.h>
#include <iostream>
#include <chrono>
#include <ctime>

#include "Settings/botSettings.hpp"
#include "lifeSkillAction.hpp"
#include "ui_mainwindow.h"
#include <uiOutput.hpp>

using namespace std;

class LifeSkill
{

	private:
		string type;

    protected:
        BotSettings *botConfig;
		map<string,GameImage> favoritesMenu;
		void clickImage(GameImage imgObject, string mouseAction, int delay, bool search);
		void accessFavoritesMenu(GameImage selection);
        bool stuckCheck(int delay);
		RECT createRect(int x, int y, int w, int h);


	public:
        LifeSkill();
        void setType(string type);
};

#endif /* LIFESKILLS_LIFESKILL_HPP_ */
