#include <Inputs/keyboard.hpp>


//-----------------------------------------------------------------------------------------------------
//				Set the mapping for different "function" keys and their corresponding VK Codes
//-----------------------------------------------------------------------------------------------------
KeyboardFunctions::KeyboardFunctions()
{
    this->comboMap["alt"]   = VK_MENU;
    this->comboMap["shift"] = VK_SHIFT;
    this->comboMap["ctrl"]  = VK_CONTROL;
    this->comboMap["enter"] = VK_RETURN;
    this->comboMap["space"] = VK_SPACE;
    this->comboMap["esc"]   = VK_ESCAPE;
}

//-----------------------------------------------------------------------------------------------------
//      Release the key
//-----------------------------------------------------------------------------------------------------

void KeyboardFunctions::releaseKey(BYTE key)
{
    keybd_event( key,
                MapVirtualKeyExA(key, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                0 );
}

void KeyboardFunctions::releaseKey(char key)
{
    keybd_event( VkKeyScanA(key),
                    MapVirtualKeyExA(VkKeyScanA(key), MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                    0 );
}

void KeyboardFunctions::releaseKey(QString key)
{
    BYTE keyPress;

    if(key.length() == 1)
    {
        char newKey = key.toLocal8Bit()[0];
        keyPress = VkKeyScanA(newKey);
    }
    else
    {
        keyPress = this->comboMap[key];
    }

    keybd_event( keyPress,
                    MapVirtualKeyExA(keyPress, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                    0 );
}


//-----------------------------------------------------------------------------------------------------
//              Press down a key
//-----------------------------------------------------------------------------------------------------

void KeyboardFunctions::pressKey(BYTE key)
{
    keybd_event( key,
                MapVirtualKeyExA(key, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                KEYEVENTF_EXTENDEDKEY | 0,
                0 );
}

void KeyboardFunctions::pressKey(char key)
{
    keybd_event( VkKeyScanA(key),
                    MapVirtualKeyExA(VkKeyScanA(key), MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | 0,
                    0 );
}

void KeyboardFunctions::pressKey(QString key)
{
    BYTE keyPress;

    if(key.length() == 1)
    {
        char newKey = key.toLocal8Bit()[0];
        keyPress = VkKeyScanA(newKey);
    }
    else
    {
        keyPress = this->comboMap[key];
    }

    keybd_event( keyPress,
                    MapVirtualKeyExA(keyPress, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | 0,
                    0 );
}

//-----------------------------------------------------------------------------------------------------
//      Press down a  key, wait for delay seconds, and then release it
//-----------------------------------------------------------------------------------------------------
void KeyboardFunctions::pressReleaseKey(QString key, int delay)
{

    BYTE keyPress;

    if(key.length() == 1)
    {
        char newKey = key.toLocal8Bit()[0];
        keyPress = VkKeyScanA(newKey);
    }
    else
    {
        keyPress = this->comboMap[key];
    }
    // Press Down
    keybd_event( keyPress,
                    MapVirtualKeyExA(keyPress, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | 0,
                    0 );

    Sleep(delay);
    // Press Up
    keybd_event( keyPress,
                    MapVirtualKeyExA(keyPress, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                    0 );
    Sleep(delay);
}

void KeyboardFunctions::pressReleaseKey(BYTE key, int delay)
{
    // Press Down
    keybd_event( key,
                    MapVirtualKeyExA(key, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | 0,
                    0 );

    Sleep(delay);
    // Press Up
    keybd_event( key,
                    MapVirtualKeyExA(key, MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                    0 );
    Sleep(delay);
}

void KeyboardFunctions::pressReleaseKey(char key, int delay)
{
    // Press Down
    keybd_event( VkKeyScanA(key),
                    MapVirtualKeyExA(VkKeyScanA(key), MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | 0,
                    0 );

    Sleep(delay);
    // Press Up
    keybd_event( VkKeyScanA(key),
                    MapVirtualKeyExA(VkKeyScanA(key), MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                    0 );
    Sleep(delay);
}


//-----------------------------------------------------------------------------------------------------
//                  Press a QString key (alt, ctrl, etc) and another key simultaneously
//-----------------------------------------------------------------------------------------------------
void KeyboardFunctions::comboPress(QString keyOne, char keyTwo)
{
    keybd_event( this->comboMap[keyOne],
                    MapVirtualKeyExA( this->comboMap[keyOne], MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | 0,
                    0 );

    keybd_event( VkKeyScanA( keyTwo ),
                            MapVirtualKeyExA(VkKeyScanA(keyTwo), MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                            KEYEVENTF_EXTENDEDKEY | 0,
                            0 );

    keybd_event( VkKeyScanA(keyTwo),
                    MapVirtualKeyExA(VkKeyScanA(keyTwo), MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                    0 );
    keybd_event( this->comboMap[keyOne],
                    MapVirtualKeyExA(this->comboMap[keyOne], MAPVK_VK_TO_VSC, GetKeyboardLayout(0)),
                    KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP,
                    0 );
}



