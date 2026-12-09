#include "extractor.h"
#include <QCoreApplication>

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    const QStringList arguments = app.arguments();
    return ReadInvoicePdfStream(arguments.size() == 2 && arguments.at(1) == QStringLiteral("--invoice-text-batch"));
}
