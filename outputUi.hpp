#ifndef OUTPUTUI_HPP
#define OUTPUTUI_HPP

#include <QMetaType>
#include <QString>
#include <QObject>


class OutputUi : public QObject
{
    Q_OBJECT

    /*public:
        OutputUi();
        OutputUi(const OutputUi &other);
        ~OutputUi();

        OutputUi(const string &output);

        QString output() const;

    private:
        QString m_output;

    */

    public:
        OutputUi(){};
        void output(std::string outputMsg);

    //public slots:
    //    void setOutputMessage(std::string output);

    signals:
        void newOutputMessage(QString n_outputMsg);

    //private:
    //    QString outputMessage;


};

//Q_DECLARE_METATYPE(OutputUi);

#endif // OUTPUTUI_HPP
