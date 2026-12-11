// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "arox/arox_infra.h"

#include "arox/arox_lang.h"
#include "arox/arox_settings.h"
#include "arox/arox_ui_settings.h"
#include "arox/arox_worker.h"
#include "arox/data/arox_database.h"
#include "arox/ui/arox_logo.h"
#include "features/translator/arox_translator.h"
#include "lang/lang_instance.h"
#include "ui/chat/chat_style_radius.h"
#include "utils/rc_manager.h"

#ifdef Q_OS_WIN
#include "arox/utils/windows_utils.h"
#endif

namespace AroxInfra {

void initLang() {
	QString id = Lang::GetInstance().id();
	QString baseId = Lang::GetInstance().baseId();
	if (id.isEmpty()) {
		LOG(("Language is not loaded"));
		return;
	}
	AroxLanguage::init();
	AroxLanguage::currentInstance()->fetchLanguage(id, baseId);
}

void initUiSettings() {
	const auto &settings = AroxSettings::getInstance();

	AroxUiSettings::setMonoFont(settings.monoFont());
	AroxUiSettings::setWideMultiplier(settings.wideMultiplier());
	AroxUiSettings::setMaterialSwitches(settings.materialSwitches());
	AroxUiSettings::setAvatarCorners(settings.avatarCorners());
	Ui::SetAppliedBubbleRadius(settings.messageBubbleRadius());
}

void initDatabase() {
	AroxDatabase::initialize();
}

void initWorker() {
	AroxWorker::initialize();
}

void initRCManager() {
	RCManager::getInstance().start();
}

void initTranslator() {
	Arox::Translator::TranslateManager::init();
}

void initIcon() {
#ifdef Q_OS_WIN
	AroxAssets::loadAppIco();
	reloadAppIconFromTaskBar();
#endif
}

void init() {
	initLang();
	initDatabase();
	initUiSettings();
	initIcon();
	initWorker();
	initRCManager();
	initTranslator();
}

}
