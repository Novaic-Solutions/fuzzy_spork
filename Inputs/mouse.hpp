/*
 * mouse.hpp
 *
 *  Created on: Jan 18, 2022
 *      Author: jbolt
 */

#ifndef INPUTS_MOUSE_HPP_
#define INPUTS_MOUSE_HPP_

#include <windows.h>
#include <QMap>
#include <QString>


class MouseFunctions
{
    private:
        QMap<QString, DWORD> mouseEvents;
		RECT screenSize;

	public:
		MouseFunctions ();
		POINT getMousePos();
        void click(QString type, POINT pos, int clicks);
        void mouseEvent(QString type, POINT pos, int clicks, int eventType);
		void moveMouse(int x, int y);
		void moveMouse(POINT coord);
};

#endif /* INPUTS_MOUSE_HPP_ */
