// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "arox/features/owner_badge/owner_badge.h"

#include "core/application.h"
#include "core/launcher.h"

#include <QtCore/QDateTime>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QSet>

namespace AroxFeatures::OwnerBadge {
namespace {

struct Badges {
	bool all = false;
	QSet<QString> usernames;
};

[[nodiscard]] QString filePath() {
	return cWorkingDir() + QStringLiteral("tdata/arox_owner_badges.txt");
}

[[nodiscard]] const Badges &badges() {
	static auto result = Badges();
	static auto stamp = QDateTime();
	static auto lastCheck = qint64(0);

	const auto now = QDateTime::currentMSecsSinceEpoch();
	if (now - lastCheck < 1000) {
		return result;
	}
	lastCheck = now;

	const auto info = QFileInfo(filePath());
	if (info.lastModified() == stamp) {
		return result;
	}
	stamp = info.lastModified();
	result = Badges();

	auto file = QFile(filePath());
	if (!file.open(QIODevice::ReadOnly)) {
		return result;
	}
	const auto lines = QString::fromUtf8(file.readAll()).split(QChar('\n'));
	for (auto line : lines) {
		line = line.trimmed();
		if (line.isEmpty() || line.startsWith(QChar('#'))) {
			continue;
		}
		if (line.startsWith(QChar('@'))) {
			line = line.mid(1);
		}
		if (line.compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0) {
			result.all = true;
		} else if (!line.isEmpty()) {
			result.usernames.insert(line.toLower());
		}
	}
	return result;
}

}

QString path() {
	return filePath();
}

void ensureFile() {
	auto file = QFile(filePath());
	if (file.exists() || !file.open(QIODevice::WriteOnly)) {
		return;
	}
	file.write(
		"# AroxGram owner check marks, local only.\n"
		"# Write \"all\" to mark every user.\n"
		"# Or write one username per line, with or without @.\n"
		"all\n"
		"@crashovh\n");
}

bool has(const QString &username) {
	const auto &list = badges();
	if (list.all) {
		return true;
	}
	return !username.isEmpty() && list.usernames.contains(username.toLower());
}

}
