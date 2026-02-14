#include "outputUi.hpp"

/*
OutputUi::OutputUi()
{
}

OutputUi::OutputUi(const OutputUi &other)
{
    m_output = other.m_output;
}

OutputUi::~OutputUi()
{}

OutputUi::OutputUi(const string &output)
{
    m_output = QString::fromStdString(output);
}

QString OutputUi::output() const
{
    return m_output;
}
*/

void OutputUi::output(const std::string outputMsg)
{
    QString message = QString::fromStdString(outputMsg);
    emit newOutputMessage(message);
}

