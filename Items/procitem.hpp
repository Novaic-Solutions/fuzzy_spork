/*
 * procMaterialType - ENUM PROC_MATERIAL
 * image - Pointer to the GameImage object that is being made. The End Result found in the Inventory
 * storageMats - QVector of Pointers corresponding to the items in storage that will be used to create
 *               the item defined with   image.
 *               In the action json definition, storage_material_1 would point to the first object
 *               in the vector, storage_material_2 would be the second.
 * inv
*/

#ifndef PROCITEM_HPP
#define PROCITEM_HPP

#include "item.hpp"


class ProcItem : public Item
{
    private:
        int procMaterialType;
        QList<GameImage*> storageMats;
        QList<GameImage*> invMats;

    public:
        ProcItem(QString iName,
                 GameImage* image,
                 QString type,
                 QList<GameImage*> storageMats,
                 QList<GameImage*> InvMats,
                 int mat);

        ProcItem(const ProcItem &other);
        ~ProcItem(){};

        int getProcMaterial();
        QList<GameImage*> getStorageMats();
        QList<GameImage*> getInvMats();

        QString getItemName() override;
        GameImage* getImage() override;
};

#endif // PROCITEM_HPP
