#include "extractor.h"
#include <QCoreApplication>

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    return ReadInvoicePdfStream(false);
}
