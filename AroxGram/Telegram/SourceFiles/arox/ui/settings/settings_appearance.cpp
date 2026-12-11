// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "arox/ui/settings/settings_appearance.h"

#include "lang_auto.h"
#include "arox/arox_settings.h"
#include "arox/arox_ui_settings.h"
#include "arox/ui/boxes/font_selector.h"
#include "arox/ui/components/avatar_corners_preview.h"
#include "arox/ui/components/icon_picker.h"
#include "arox/ui/settings/arox_builder.h"
#include "arox/ui/settings/settings_arox_utils.h"
#include "arox/ui/settings/settings_main.h"
#include "inline_bots/bot_attach_web_view.h"
#include "main/main_session.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "styles/style_arox_icons.h"
#include "styles/style_arox_styles.h"
#include "styles/style_dialogs.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "ui/painter.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/padding_wrap.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

namespace Settings {

using namespace Builder;
using namespace AroxBuilder;

namespace {

bool HasDrawerBots(not_null<Window::SessionController*> controller) {
	// todo: maybe iterate through all accounts
	const auto bots = &controller->session().attachWebView();
	for (const auto &bot : bots->attachBots()) {
		if (!bot.inMainMenu || !bot.media) {
			continue;
		}
		return true;
	}
	return false;
}

void BuildAppIcon(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle({
		.id = u"arox/appIcon"_q,
		.title = tr::arox_AppIconHeader(),
	});

	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<IconPicker>(ctx.container),
			.margin = st::settingsButtonNoIcon.padding,
		};
	});

#if defined Q_OS_WIN || defined Q_OS_MAC
	builder.addDivider();
	builder.addSkip();
	arox.addSettingToggle({
		.id = u"arox/hideNotificationBadge"_q,
		.title = tr::arox_HideNotificationBadge(),
		.getter = &AroxSettings::hideNotificationBadge,
		.setter = &AroxSettings::setHideNotificationBadge,
	});
	builder.addSkip();
	builder.addDividerText(tr::arox_HideNotificationBadgeDescription());
	builder.addSkip();
#else
    builder.addDivider();
    builder.addSkip();
#endif
}

void BuildAvatarCorners(SectionBuilder &builder, AroxSectionBuilder &arox) {
	auto *settings = &AroxSettings::getInstance();
	const auto controller = builder.controller();

	const auto mapRadius = [](int val)
	{
		if (val == 0) {
			return tr::arox_AvatarCornersSquare(tr::now).toUpper();
		} else if (val == AroxUiSettings::kMaxAvatarCorners) {
			return tr::arox_AvatarCornersCircle(tr::now).toUpper();
		}
		return QString::number(val);
	};

	builder.add([=](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		const auto container = ctx.container;
		auto title = object_ptr<Ui::FlatLabel>(
			container,
			tr::arox_AvatarCorners(),
			st::defaultSubsectionTitle);
		const auto titleRaw = title.data();

		const auto badge = Ui::CreateChild<Ui::PaddingWrap<Ui::FlatLabel>>(
			container,
			object_ptr<Ui::FlatLabel>(
				container,
				settings->avatarCornersValue() | rpl::map(mapRadius),
				st::settingsPremiumNewBadge),
			st::aroxBetaBadgePadding);
		badge->show();
		badge->setAttribute(Qt::WA_TransparentForMouseEvents);
		badge->paintRequest() | rpl::on_next([=] {
			auto p = QPainter(badge);
			auto hq = PainterHighQualityEnabler(p);
			p.setPen(Qt::NoPen);
			p.setBrush(st::windowBgActive);
			const auto r = st::aroxBetaBadgePadding.left();
			p.drawRoundedRect(badge->rect(), r, r);
		}, badge->lifetime());

		titleRaw->geometryValue() | rpl::on_next([=](QRect geometry) {
			badge->moveToLeft(
				geometry.x()
					+ titleRaw->textMaxWidth()
					+ st::settingsPremiumNewBadgePosition.x(),
				geometry.y()
					+ (geometry.height() - badge->height()) / 2);
		}, badge->lifetime());

		return {
			.widget = std::move(title),
			.margin = st::defaultSubsectionTitlePadding,
		};
	}, [] {
		return SearchEntry{
			.id = u"arox/avatarCorners"_q,
			.title = tr::arox_AvatarCorners(tr::now),
		};
	});

	auto *previewRaw = static_cast<AvatarCornersPreview*>(nullptr);
	builder.add([&](const Builder::WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		auto preview = object_ptr<AvatarCornersPreview>(
			ctx.container,
			controller);
		previewRaw = preview.data();
		const auto vMargin = st::settingsButtonNoIcon.padding
			- st::defaultDialogRow.padding;
		return {
			.widget = std::move(preview),
			.margin = QMargins(0, vMargin.top(), 0, vMargin.bottom()),
		};
	});

	arox.addSlider({
		.id = u"arox/avatarCornersSlider"_q,
		.title = rpl::single(QString()),
		.showTitle = false,
		.steps = AroxUiSettings::kMaxAvatarCorners + 1,
		.current = settings->avatarCorners(),
		.onChanged = [=](int val) {
			AroxSettings::getInstance().setAvatarCorners(val);
			if (previewRaw) {
				previewRaw->update();
			}
		},
		.onFinalChanged = [=](int val) {
			AroxSettings::getInstance().setAvatarCorners(val);
			ShowRestartPrompt(controller);
		},
	});

	arox.addSettingToggle({
		.id = u"arox/singleCornerRadius"_q,
		.title = tr::arox_SingleCornerRadius(),
		.getter = &AroxSettings::singleCornerRadius,
		.setter = &AroxSettings::setSingleCornerRadius,
	});

	builder.addSkip();
	builder.addDividerText(tr::arox_SingleCornerRadiusDescription());
	builder.addSkip();
}

void BuildAppearance(SectionBuilder &builder, AroxSectionBuilder &arox) {
	auto *settings = &AroxSettings::getInstance();

	builder.addSubsectionTitle(tr::arox_CategoryAppearance());

	arox.addSettingToggle({
		.id = u"arox/materialSwitches"_q,
		.altIds = { u"arox/newSwitchStyle"_q },
		.title = tr::arox_MaterialSwitches(),
		.getter = &AroxSettings::materialSwitches,
		.setter = &AroxSettings::setMaterialSwitches,
	});
	arox.addSettingToggle({
		.id = u"arox/disableCustomBackgrounds"_q,
		.altIds = { u"arox/customThemes"_q },
		.title = tr::arox_DisableCustomBackgrounds(),
		.getter = &AroxSettings::disableCustomBackgrounds,
		.setter = &AroxSettings::setDisableCustomBackgrounds,
	});
	arox.addSettingToggle({
		.id = u"arox/hidePremiumStatuses"_q,
		.title = tr::arox_HidePremiumStatuses(),
		.getter = &AroxSettings::hidePremiumStatuses,
		.setter = &AroxSettings::setHidePremiumStatuses,
	});

	const auto controller = builder.controller();
	builder.addButton({
		.id = u"arox/monoFont"_q,
		.title = tr::arox_MonospaceFont(),
		.st = &st::settingsButtonNoIcon,
		.label = rpl::single(
			settings->monoFont().isEmpty()
				? tr::arox_FontDefault(tr::now)
				: settings->monoFont()),
		.onClick = [=] {
			AroxUi::FontSelectorBox::Show(
				controller,
				[=](const QString &font) {
					AroxSettings::getInstance().setMonoFont(font);
				});
		},
	});

	arox.addSectionDivider();
}

void BuildChatFolders(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle(tr::arox_ChatFoldersHeader());

	arox.addSettingToggle({
		.id = u"arox/hideNotificationCounters"_q,
		.altIds = { u"arox/tabCounter"_q },
		.title = tr::arox_HideNotificationCounters(),
		.getter = &AroxSettings::hideNotificationCounters,
		.setter = &AroxSettings::setHideNotificationCounters,
	});
	arox.addSettingToggle({
		.id = u"arox/hideAllChatsFolder"_q,
		.altIds = { u"arox/hideAllChats"_q },
		.title = tr::arox_HideAllChats(),
		.getter = &AroxSettings::hideAllChatsFolder,
		.setter = &AroxSettings::setHideAllChatsFolder,
	});

	arox.addSectionDivider();
}

void BuildTrayElements(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle(tr::arox_TrayElementsHeader());

	arox.addSettingToggle({
		.id = u"arox/showGhostToggleInTray"_q,
		.title = tr::arox_EnableGhostModeTray(),
		.getter = &AroxSettings::showGhostToggleInTray,
		.setter = &AroxSettings::setShowGhostToggleInTray,
	});

#if defined Q_OS_WIN || defined Q_OS_MAC
	arox.addSettingToggle({
		.id = u"arox/showStreamerToggleInTray"_q,
		.title = tr::arox_EnableStreamerModeTray(),
		.getter = &AroxSettings::showStreamerToggleInTray,
		.setter = &AroxSettings::setShowStreamerToggleInTray,
	});
#endif

	arox.addSectionDivider();
}

void BuildDrawerElements(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle(tr::arox_DrawerElementsHeader());

	arox.addSettingToggle({
		.id = u"arox/showMyProfileInDrawer"_q,
		.title = tr::lng_menu_my_profile(),
		.getter = &AroxSettings::showMyProfileInDrawer,
		.setter = &AroxSettings::setShowMyProfileInDrawer,
		.icon = { &st::menuIconProfile },
	});

	const auto controller = builder.controller();
	if (controller && HasDrawerBots(controller)) {
		arox.addSettingToggle({
			.id = u"arox/showBotsInDrawer"_q,
			.title = tr::lng_filters_type_bots(),
			.getter = &AroxSettings::showBotsInDrawer,
			.setter = &AroxSettings::setShowBotsInDrawer,
			.icon = { &st::menuIconBot },
		});
	}

	arox.addSettingToggle({
		.id = u"arox/showNewGroupInDrawer"_q,
		.title = tr::lng_create_group_title(),
		.getter = &AroxSettings::showNewGroupInDrawer,
		.setter = &AroxSettings::setShowNewGroupInDrawer,
		.icon = { &st::menuIconGroups },
	});
	arox.addSettingToggle({
		.id = u"arox/showNewChannelInDrawer"_q,
		.title = tr::lng_create_channel_title(),
		.getter = &AroxSettings::showNewChannelInDrawer,
		.setter = &AroxSettings::setShowNewChannelInDrawer,
		.icon = { &st::menuIconChannel },
	});
	arox.addSettingToggle({
		.id = u"arox/showContactsInDrawer"_q,
		.title = tr::lng_menu_contacts(),
		.getter = &AroxSettings::showContactsInDrawer,
		.setter = &AroxSettings::setShowContactsInDrawer,
		.icon = { &st::menuIconUserShow },
	});
	arox.addSettingToggle({
		.id = u"arox/showCallsInDrawer"_q,
		.title = tr::lng_menu_calls(),
		.getter = &AroxSettings::showCallsInDrawer,
		.setter = &AroxSettings::setShowCallsInDrawer,
		.icon = { &st::menuIconPhone },
	});
	arox.addSettingToggle({
		.id = u"arox/showSavedMessagesInDrawer"_q,
		.title = tr::lng_saved_messages(),
		.getter = &AroxSettings::showSavedMessagesInDrawer,
		.setter = &AroxSettings::setShowSavedMessagesInDrawer,
		.icon = { &st::menuIconSavedMessages },
	});
	arox.addSettingToggle({
		.id = u"arox/showLReadToggleInDrawer"_q,
		.title = tr::arox_LReadMessages(),
		.getter = &AroxSettings::showLReadToggleInDrawer,
		.setter = &AroxSettings::setShowLReadToggleInDrawer,
		.icon = { &st::aroxLReadMenuIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showSReadToggleInDrawer"_q,
		.title = tr::arox_SReadMessages(),
		.getter = &AroxSettings::showSReadToggleInDrawer,
		.setter = &AroxSettings::setShowSReadToggleInDrawer,
		.icon = { &st::aroxSReadMenuIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showNightModeToggleInDrawer"_q,
		.title = tr::lng_menu_night_mode(),
		.getter = &AroxSettings::showNightModeToggleInDrawer,
		.setter = &AroxSettings::setShowNightModeToggleInDrawer,
		.icon = { &st::menuIconNightMode },
	});
	arox.addSettingToggle({
		.id = u"arox/showGhostToggleInDrawer"_q,
		.title = tr::arox_GhostModeToggle(),
		.getter = &AroxSettings::showGhostToggleInDrawer,
		.setter = &AroxSettings::setShowGhostToggleInDrawer,
		.icon = { &st::aroxGhostIcon },
	});

#if defined Q_OS_WIN || defined Q_OS_MAC
	arox.addSettingToggle({
		.id = u"arox/showStreamerToggleInDrawer"_q,
		.title = tr::arox_StreamerModeToggle(),
		.getter = &AroxSettings::showStreamerToggleInDrawer,
		.setter = &AroxSettings::setShowStreamerToggleInDrawer,
		.icon = { &st::aroxStreamerModeMenuIcon },
	});
#endif

	builder.addSkip();
}

const auto kMeta = BuildHelper({
	.id = AroxAppearance::Id(),
	.parentId = AroxMain::Id(),
	.title = &tr::arox_CategoryAppearance,
	.icon = &st::menuIconPalette,
}, [](SectionBuilder &builder) {
	auto arox = AroxSectionBuilder(builder);

	builder.addSkip();
	BuildAppIcon(builder, arox);
	BuildAvatarCorners(builder, arox);
	BuildAppearance(builder, arox);
	BuildChatFolders(builder, arox);
	BuildTrayElements(builder, arox);
	BuildDrawerElements(builder, arox);
	builder.addSkip();
});

} // namespace

rpl::producer<QString> AroxAppearance::title() {
	return tr::arox_CategoryAppearance();
}

AroxAppearance::AroxAppearance(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void AroxAppearance::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type AroxAppearanceId() {
	return AroxAppearance::Id();
}

} // namespace Settings
