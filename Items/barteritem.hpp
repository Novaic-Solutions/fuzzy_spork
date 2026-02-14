
#ifndef BARTERITEM_HPP
#define BARTERITEM_HPP

#include "item.hpp"





class BarterItem : public Item
{
    private:
        int itemGrade;
        int status;
        int sellable;
        QString location;
        GameImage* incoming;
        GameImage* outgoing;


    public:
        BarterItem( QString workItemType,
                    QString itemName,
                    GameImage* image,
                    int itemGrade,
                    int status,
                    int sellable,
                    QString location);

        BarterItem(const BarterItem &other);
        ~BarterItem(){};

        QString getItemName() override;
        GameImage* getImage() override;


        int getItemGrade();
        int getStatus();
        int getSellable();
        GameImage* getIncoming();
        GameImage* getOutgoing();
        QString getLocation();

        void setItemGrade(int grade);
        void setStatus(int status);
        void setSellable(int sellable);
        void setIncoming(GameImage* incoming);
        void setOutgoing(GameImage* outgoing);
        void setLocation(QString location);
        void setSearchArea(RECT searchArea);
};

#endif // BARTERITEM_HPP
