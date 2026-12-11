// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "arox/features/snippets/snippets.h"

#include "core/application.h"
#include "core/launcher.h"

#include <QtCore/QDateTime>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>

#include <vector>

namespace AroxFeatures::Snippets {
namespace {

struct Entry {
	QString trigger;
	QString text;
};

[[nodiscard]] QString filePath() {
	return cWorkingDir() + QStringLiteral("tdata/arox_snippets.txt");
}

[[nodiscard]] const std::vector<Entry> &entries() {
	static auto result = std::vector<Entry>();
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
	result.clear();

	auto file = QFile(filePath());
	if (!file.open(QIODevice::ReadOnly)) {
		return result;
	}
	const auto lines = QString::fromUtf8(file.readAll()).split(QChar('\n'));
	for (const auto &raw : lines) {
		const auto line = raw.trimmed();
		if (line.isEmpty() || line.startsWith(QChar('#'))) {
			continue;
		}
		const auto separator = line.indexOf(QChar('='));
		if (separator <= 0) {
			continue;
		}
		const auto trigger = line.left(separator).trimmed();
		auto text = line.mid(separator + 1).trimmed();
		text.replace(QStringLiteral("\\n"), QStringLiteral("\n"));
		if (!trigger.isEmpty() && !text.isEmpty()) {
			result.push_back({ trigger, text });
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
		"# AroxGram snippets. One rule per line: trigger = text\n"
		"# Use \\n for a line break. Lines that start with # are comments.\n"
		"# Example:\n"
		"# /addr = 1 Main Street\n");
}

QString expand(const QString &text) {
	if (text.isEmpty()) {
		return text;
	}
	auto result = text;
	for (const auto &entry : entries()) {
		auto from = 0;
		while (true) {
			const auto found = result.indexOf(entry.trigger, from);
			if (found < 0) {
				break;
			}
			const auto before = (found > 0)
				? result[found - 1]
				: QChar(' ');
			const auto end = found + entry.trigger.size();
			const auto after = (end < result.size())
				? result[end]
				: QChar(' ');
			if (before.isLetterOrNumber() || after.isLetterOrNumber()) {
				from = end;
				continue;
			}
			result.replace(found, entry.trigger.size(), entry.text);
			from = found + entry.text.size();
		}
	}
	return result;
}

}
