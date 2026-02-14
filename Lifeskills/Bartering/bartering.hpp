/*
 * bartering.hpp
 *
 *  Created on: Jan 31, 2022
 *      Author: jbolt
 *
 *  NOTE::::
 *
 *  Add the StuckCheck functionality into the lifeskill header
 *  Add the selling function for orange grade items coming into ilya.
 */
#ifndef LIFESKILLS_BARTERING_BARTERING_HPP_
#define LIFESKILLS_BARTERING_BARTERING_HPP_

#include <windows.h>
#include <iostream>
#include <array>
#include "barteringImage.hpp"
#include "Lifeskills/lifeskill.hpp"
#include "barterGui.hpp"

using namespace std;

class Bartering : public LifeSkill
{
	private:
        int CONTINUE_BARTERING;
        bool PROBLEM;
        // not currently used, but will be an option
        // on the gui to set this
        int BARTER_SELLING;

        BarterGui *bGuiPtr;

        void backupShip();
        void disembarkShip();
        void exchangeBarterItems();
        POINT findCarrackIcon();
        void ilyaActions(BarterImage outgoing, BarterImage incoming);
        void interactWithBarterNpc();
        void loadCargo(BarterImage outgoing, BarterImage incoming);
        void performBarter(BarterImage outgoing);
        char totalToGive(string grade);
        void sailingWaitLoop();
        void walkToWharf();
        POINT wharfInteraction(string action);

    public:
        Bartering(){};
        //void initBartering(vector<array<BarterImage,2>> *transactPtr);
        void initBartering();
        void setBarterGui(BarterGui *bGuiPtr);
        void beginBarter(BarterImage outgoing, BarterImage incoming);
};

#endif /* LIFESKILLS_BARTERING_BARTERING_HPP_ */
