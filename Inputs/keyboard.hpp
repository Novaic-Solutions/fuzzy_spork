/*
 * keyboard.hpp
 *
 *  Created on: Jan 18, 2022
 *      Author: jbolt
 */
#ifndef KEYBOARD_HPP_
#define KEYBOARD_HPP_

#include "Windows.h"
#include <iostream>
#include <QString>
#include <QMap>


class KeyboardFunctions
{

	private:
        QMap<QString, BYTE> comboMap;

	public:
		KeyboardFunctions ();
		void pressReleaseKey(char key, int delay);
        void pressReleaseKey(QString keyCombo, int delay);
		void pressReleaseKey(BYTE key, int delay);
		void pressKey(char key);
		void pressKey(BYTE key);
        void pressKey(QString key);
        void releaseKey(QString key);
		void releaseKey(char key);
		void releaseKey(BYTE key);
        void comboPress(QString keyOne, char keyTwo);
};

#endif /* KEYBOARD_HPP_ */
