// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "arox/ui/settings/settings_general.h"

#include "lang_auto.h"
#include "arox/arox_settings.h"
#include "arox/ui/settings/arox_builder.h"
#include "arox/ui/settings/settings_arox_utils.h"
#include "arox/ui/settings/settings_main.h"
#include "base/platform/base_platform_info.h"
#include "core/application.h"
#include "lang/lang_text_entity.h"
#include "platform/platform_translate_provider.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "ui/boxes/single_choice_box.h"
#include "ui/toast/toast.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"

namespace Settings {

using namespace Builder;
using namespace AroxBuilder;

namespace {

void BuildTranslator(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle(tr::lng_translate_settings_subtitle());

	auto *settings = &AroxSettings::getInstance();

	const auto options = std::vector{
		std::pair(TranslationProvider::Telegram, QString("Telegram")),
		std::pair(TranslationProvider::Google, QString("Google")),
		std::pair(TranslationProvider::Yandex, QString("Yandex")),
	};
	const auto nativeAvailable = Platform::IsTranslateProviderAvailable();
	auto availableOptions = options;
	if (nativeAvailable) {
		availableOptions.push_back(std::pair(
			TranslationProvider::Native,
			[] {
				if constexpr (Platform::IsMac()) {
					return QString("macOS");
				} else if constexpr (Platform::IsWindows()) {
					return QString("Windows");
				} else {
					return QString("Linux");
				}
			}()));
	}
	auto optionLabels = std::vector<QString>();
	optionLabels.reserve(availableOptions.size());
	for (const auto &option : availableOptions) {
		optionLabels.push_back(option.second);
	}

	const auto getIndex = [=](TranslationProvider val) {
		const auto i = ranges::find(
			availableOptions,
			val,
			&std::pair<TranslationProvider, QString>::first);
		return (i != end(availableOptions))
			? int(i - begin(availableOptions))
			: 0;
	};

	auto currentVal = AroxSettings::getInstance().translationProviderValue()
		| rpl::map(getIndex)
		| rpl::map([=](int val) { return availableOptions[val].second; });

	const auto button = builder.addButton({
		.id = u"arox/translationProvider"_q,
		.title = tr::arox_TranslationProvider(),
		.st = &st::settingsButtonNoIcon,
		.label = std::move(currentVal),
		.onClick = [=] {
			if (const auto controller = Core::App().activeWindow()->sessionController()) {
				controller->show(Box(
						[=](not_null<Ui::GenericBox*> box) {
							const auto save = [=](int index) {
								const auto option = availableOptions[index].first;
								AroxSettings::getInstance().setTranslationProvider(option);

								if constexpr (Platform::IsMac()) {
									if (option == TranslationProvider::Native) {
										controller->showToast(Ui::Toast::Config{
											.text = tr::lng_translate_settings_use_platform_mac_about(tr::now, tr::rich),
											.duration = 6 * crl::time(1000)
										});
									}
								}
							};
							SingleChoiceBox(box, {
								.title = tr::arox_TranslationProvider(),
								.options = optionLabels,
								.initialSelection = getIndex(settings->translationProvider()),
								.callback = save,
							});
						}));
			}
		},
	});
	if (button) {
		arox.addBetaBadge(button);
	}
}

void BuildShowPeerId(SectionBuilder &builder) {
	auto *settings = &AroxSettings::getInstance();

	const auto options = std::vector{
		QString(tr::arox_SettingsShowID_Hide(tr::now)),
		QString("Telegram API"),
		QString("Bot API")
	};

	auto currentVal = AroxSettings::getInstance().showPeerIdValue()
		| rpl::map([=](PeerIdDisplay val) {
			return options[static_cast<int>(val)];
		});

	const auto controller = builder.controller();
	builder.addButton({
		.id = u"arox/showPeerId"_q,
		.altIds = { u"arox/showIdAndDc"_q },
		.title = tr::arox_SettingsShowID(),
		.st = &st::settingsButtonNoIcon,
		.label = std::move(currentVal),
		.onClick = [=] {
			controller->show(Box(
				[=](not_null<Ui::GenericBox*> box) {
					const auto save = [=](int index) {
						AroxSettings::getInstance().setShowPeerId(
							static_cast<PeerIdDisplay>(index));
					};
					SingleChoiceBox(box, {
						.title = tr::arox_SettingsShowID(),
						.options = options,
						.initialSelection = static_cast<int>(settings->showPeerId()),
						.callback = save,
					});
				}));
		},
	});
}

void BuildQoLToggles(SectionBuilder &builder, AroxSectionBuilder &arox) {
	auto *settings = &AroxSettings::getInstance();

	BuildTranslator(builder, arox);
	arox.addSectionDivider();

	builder.addSubsectionTitle(tr::arox_CategoryGeneral());

	const auto controller = builder.controller();
	arox.addToggle({
		.id = u"arox/disableStories"_q,
		.altIds = { u"arox/hideStories"_q },
		.title = tr::arox_DisableStories(),
		.getter = [=] { return settings->disableStories(); },
		.setter = [=](bool enabled) {
			AroxSettings::getInstance().setDisableStories(enabled);
			ShowRestartPrompt(controller);
		},
	});

	arox.addSettingToggle({
		.id = u"arox/disableOpenLinkWarning"_q,
		.title = tr::arox_DisableOpenLinkWarning(),
		.getter = &AroxSettings::disableOpenLinkWarning,
		.setter = &AroxSettings::setDisableOpenLinkWarning,
	});

	arox.addCollapsibleToggle({
		.id = u"arox/similarChannels"_q,
		.title = tr::arox_DisableSimilarChannels(),
		.checkboxes = {
			NestedEntry{
				tr::arox_CollapseSimilarChannels(tr::now),
				[] { return AroxSettings::getInstance().collapseSimilarChannels(); },
				[](bool v) { AroxSettings::getInstance().setCollapseSimilarChannels(v); }
			},
			NestedEntry{
				tr::arox_HideSimilarChannelsTab(tr::now),
				[] { return AroxSettings::getInstance().hideSimilarChannels(); },
				[](bool v) { AroxSettings::getInstance().setHideSimilarChannels(v); }
			}
		},
		.toggledWhenAll = true,
	});

	arox.addSettingToggle({
		.id = u"arox/disableNotificationsDelay"_q,
		.title = tr::arox_DisableNotificationsDelay(),
		.getter = &AroxSettings::disableNotificationsDelay,
		.setter = &AroxSettings::setDisableNotificationsDelay,
	});

	arox.addSectionDivider();

	const auto zalgoButton = builder.addButton({
		.id = u"arox/filterZalgo"_q,
		.title = tr::arox_FilterZalgo(),
		.st = &st::settingsButtonNoIcon,
		.toggled = rpl::single(settings->filterZalgo()),
	});
	if (zalgoButton) {
		zalgoButton->toggledValue(
		) | rpl::filter(
			[=](bool enabled) {
				return (enabled != settings->filterZalgo());
			}
		) | on_next(
			[=](bool enabled) {
				AroxSettings::getInstance().setFilterZalgo(enabled);
				ShowRestartPrompt(controller);
			},
			zalgoButton->lifetime());
		arox.addBetaBadge(zalgoButton);
	}

	arox.addSettingToggle({
		.id = u"arox/improveLinkPreviews"_q,
		.title = tr::arox_ImproveLinkPreviews(),
		.getter = &AroxSettings::improveLinkPreviews,
		.setter = &AroxSettings::setImproveLinkPreviews,
	});
	arox.addCollapsibleToggle({
		.id = u"arox/confirmations"_q,
		.title = tr::arox_ConfirmationsTitle(),
		.checkboxes = {
			NestedEntry{
				tr::arox_StickerConfirmation(tr::now),
				[] { return AroxSettings::getInstance().stickerConfirmation(); },
				[](bool v) { AroxSettings::getInstance().setStickerConfirmation(v); }
			},
			NestedEntry{
				tr::arox_GIFConfirmation(tr::now),
				[] { return AroxSettings::getInstance().gifConfirmation(); },
				[](bool v) { AroxSettings::getInstance().setGifConfirmation(v); }
			},
			NestedEntry{
				tr::arox_VoiceConfirmation(tr::now),
				[] { return AroxSettings::getInstance().voiceConfirmation(); },
				[](bool v) { AroxSettings::getInstance().setVoiceConfirmation(v); }
			},
			NestedEntry{
				tr::arox_RoundConfirmation(tr::now),
				[] { return AroxSettings::getInstance().roundConfirmation(); },
				[](bool v) { AroxSettings::getInstance().setRoundConfirmation(v); }
			}
		},
		.toggledWhenAll = false,
	});
	arox.addSettingToggle({
		.id = u"arox/showMessageSeconds"_q,
		.altIds = { u"arox/formatTimeWithSeconds"_q },
		.title = tr::arox_SettingsShowMessageSeconds(),
		.getter = &AroxSettings::showMessageSeconds,
		.setter = &AroxSettings::setShowMessageSeconds,
	});

	BuildShowPeerId(builder);

	arox.addSectionDivider();

	builder.addSubsectionTitle(rpl::single(QString("Webview")));

	arox.addSettingToggle({
		.id = u"arox/spoofWebviewAsAndroid"_q,
		.title = tr::arox_SettingsSpoofWebviewAsAndroid(),
		.getter = &AroxSettings::spoofWebviewAsAndroid,
		.setter = &AroxSettings::setSpoofWebviewAsAndroid,
	});

	arox.addCollapsibleToggle({
		.id = u"arox/biggerWindow"_q,
		.title = tr::arox_SettingsBiggerWindow(),
		.checkboxes = {
			NestedEntry{
				tr::arox_SettingsIncreaseWebviewHeight(tr::now),
				[] { return AroxSettings::getInstance().increaseWebviewHeight(); },
				[](bool v) { AroxSettings::getInstance().setIncreaseWebviewHeight(v); }
			},
			NestedEntry{
				tr::arox_SettingsIncreaseWebviewWidth(tr::now),
				[] { return AroxSettings::getInstance().increaseWebviewWidth(); },
				[](bool v) { AroxSettings::getInstance().setIncreaseWebviewWidth(v); }
			}
		},
		.toggledWhenAll = false,
	});
}

const auto kMeta = BuildHelper({
	.id = AroxGeneral::Id(),
	.parentId = AroxMain::Id(),
	.title = &tr::arox_CategoryGeneral,
	.icon = &st::menuIconShowAll,
}, [](SectionBuilder &builder) {
	auto arox = AroxSectionBuilder(builder);

	builder.addSkip();
	BuildQoLToggles(builder, arox);
	builder.addSkip();
});

} // namespace

rpl::producer<QString> AroxGeneral::title() {
	return tr::arox_CategoryGeneral();
}

AroxGeneral::AroxGeneral(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void AroxGeneral::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type AroxGeneralId() {
	return AroxGeneral::Id();
}

} // namespace Settings
