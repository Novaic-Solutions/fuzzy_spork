/*
 * processing.hpp
 *
 *  Created on: Jan 20, 2022
 *      Author: jbolt
 */
#ifndef PROCESSING_HPP
#define PROCESSING_HPP

#include <windows.h>
#include <iostream>
#include "Lifeskills/lifeskill.hpp"
#include "qcheckbox.h"
#include "regex"

using namespace std;

/*
 *  The actual processing loop calls clickImage and passes in the GameImage
 *  for everything from finding it on the screen to clicking it to putting it
 *  into the proper inventory.
*/

class Processing : public LifeSkill
{
    private:
        string getImageName(string material, string type);

        void processingWaitLoop();
        void stashInventoryItems(GameImage img);
        void addMaterialUiImage(string imgName);
        void addComboMaterialUiImage(string comboMat);

        bool checkOverweight();
        string processingType;
        map<string,list<string>> comboMats;
        map<string,GameImage> uiImages;


    public:
        Processing(){};
        void populateUiImages();
        void setProcessingType(string type);
        void accessStorage();

        void initProcessing(string procType, QList<QCheckBox *> singleMaterials);
        void initProcessing(string procType, QList<QCheckBox *> singleMaterials, QList<QCheckBox *> comboMaterials);

        void beginProcessing(int flags, GameImage matStoreOne, GameImage matStoreTwo, GameImage matInvOne, GameImage matInvTwo);
};

#endif // PROCESSING_HPP
