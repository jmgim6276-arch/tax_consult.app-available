#pragma once
#include "customermessage.h"
#include "inputfeedback.h"

namespace CustomerError {
inline void Show(QWidget* owner, const QString& text)
{
    if (!text.isEmpty()) InputFeedback::Show(owner, Safe(text));
}
}
