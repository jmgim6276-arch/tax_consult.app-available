#pragma once
#include <QStringList>
class QPlainTextEdit;
// Original rendering helper isolated from func.cpp. No account usage counters.
bool StepShowPlainText(int& line, int& character, QPlainTextEdit* output, QStringList& text);
