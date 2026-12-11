// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include <QtCore/QString>

namespace AroxFeatures::Snippets {

[[nodiscard]] QString path();
void ensureFile();
[[nodiscard]] QString expand(const QString &text);

}
