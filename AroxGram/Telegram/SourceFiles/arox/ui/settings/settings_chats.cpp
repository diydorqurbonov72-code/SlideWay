// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "arox/ui/settings/settings_chats.h"

#include "lang_auto.h"
#include "arox/arox_settings.h"
#include "arox/ui/boxes/edit_mark_box.h"
#include "arox/ui/components/message_preview.h"
#include "arox/ui/settings/arox_builder.h"
#include "arox/ui/settings/settings_arox_utils.h"
#include "arox/ui/settings/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "styles/style_arox_icons.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

#include <memory>

namespace Settings {

using namespace Builder;
using namespace AroxBuilder;

namespace {

struct PreviewState {
	MessagePreview *widget = nullptr;
};

void BuildStickersAndEmoji(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle(tr::lng_settings_stickers_emoji());

	arox.addSettingToggle({
		.id = u"arox/showOnlyAddedEmojisAndStickers"_q,
		.title = tr::arox_ShowOnlyAddedEmojisAndStickers(),
		.getter = &AroxSettings::showOnlyAddedEmojisAndStickers,
		.setter = &AroxSettings::setShowOnlyAddedEmojisAndStickers,
	});

	arox.addSettingToggle({
		.id = u"arox/unlimitedRecentStickers"_q,
		.altIds = { u"arox/recentStickersCount"_q },
		.title = tr::arox_SettingsUnlimitedRecentStickers(),
		.getter = &AroxSettings::unlimitedRecentStickers,
		.setter = &AroxSettings::setUnlimitedRecentStickers,
	});

	arox.addCollapsibleToggle({
		.id = u"arox/hideReactions"_q,
		.title = tr::arox_HideReactions(),
		.checkboxes = {
			NestedEntry{
				tr::arox_HideReactionsInChannels(tr::now),
				[] { return !AroxSettings::getInstance().showChannelReactions(); },
				[](bool v) { AroxSettings::getInstance().setShowChannelReactions(!v); }
			},
			NestedEntry{
				tr::arox_HideReactionsInGroups(tr::now),
				[] { return !AroxSettings::getInstance().showGroupReactions(); },
				[](bool v) { AroxSettings::getInstance().setShowGroupReactions(!v); }
			},
			NestedEntry{
				tr::arox_HideReactionsInPrivateChats(tr::now),
				[] { return !AroxSettings::getInstance().showPrivateChatReactions(); },
				[](bool v) { AroxSettings::getInstance().setShowPrivateChatReactions(!v); }
			}
		},
		.toggledWhenAll = false,
	});

	arox.addSectionDivider();
}

void BuildGroupsAndChannels(SectionBuilder &builder, AroxSectionBuilder &arox) {
	auto *settings = &AroxSettings::getInstance();

	builder.addSubsectionTitle(tr::lng_premium_double_limits_subtitle_channels());

	arox.addChooseButton({
		.id = u"arox/channelBottomButton"_q,
		.altIds = { u"arox/bottomButton"_q },
		.title = tr::arox_ChannelBottomButton(),
		.boxTitle = tr::arox_ChannelBottomButton(),
		.initialSelection = static_cast<int>(settings->channelBottomButton()),
		.options = {
			tr::arox_ChannelBottomButtonHide(tr::now),
			tr::arox_ChannelBottomButtonMute(tr::now),
			tr::arox_ChannelBottomButtonDiscuss(tr::now),
		},
		.setter = [](int index) {
			AroxSettings::getInstance().setChannelBottomButton(
				static_cast<ChannelBottomButton>(index));
		},
	});

	arox.addSettingToggle({
		.id = u"arox/quickAdminShortcuts"_q,
		.title = tr::arox_QuickAdminShortcuts(),
		.getter = &AroxSettings::quickAdminShortcuts,
		.setter = &AroxSettings::setQuickAdminShortcuts,
	});
	arox.addSettingToggle({
		.id = u"arox/disableGreetingSticker"_q,
		.title = tr::arox_DisableGreetingSticker(),
		.getter = &AroxSettings::disableGreetingSticker,
		.setter = &AroxSettings::setDisableGreetingSticker,
	});
	arox.addSettingToggle({
		.id = u"arox/showMessageShot"_q,
		.title = tr::arox_SettingsShowMessageShot(),
		.getter = &AroxSettings::showMessageShot,
		.setter = &AroxSettings::setShowMessageShot,
	});

	builder.addSkip();
	builder.addDividerText(tr::arox_SettingsShowMessageShotDescription());
	builder.addSkip();
}

void BuildMarks(
		SectionBuilder &builder,
		AroxSectionBuilder &arox,
		std::shared_ptr<PreviewState> previewState) {
	auto *settings = &AroxSettings::getInstance();
	const auto controller = builder.controller();

	builder.addSubsectionTitle(tr::lng_settings_messages());

	builder.add([=](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		auto preview = object_ptr<MessagePreview>(ctx.container, controller);
		previewState->widget = preview.data();
		return {
			.widget = std::move(preview),
			.margin = style::margins(
				0,
				st::defaultVerticalListSkip,
				0,
				st::settingsPrivacySkipTop),
		};
	});

	arox.addSettingToggle({
		.id = u"arox/replaceBottomInfoWithIcons"_q,
		.altIds = { u"arox/replaceEditedWithIcon"_q },
		.title = tr::arox_ReplaceMarksWithIcons(),
		.getter = &AroxSettings::replaceBottomInfoWithIcons,
		.setter = &AroxSettings::setReplaceBottomInfoWithIcons,
	});

	builder.scope([&] {
		builder.addButton({
			.id = u"arox/deletedMark"_q,
			.title = tr::arox_DeletedMarkText(),
			.st = &st::settingsButtonNoIcon,
			.label = AroxSettings::getInstance().deletedMarkValue(),
			.onClick = [=] {
				auto box = Box<EditMarkBox>(
					tr::arox_DeletedMarkText(),
					settings->deletedMark(),
					QString("🧹"),
					[=](const QString &value) {
						AroxSettings::getInstance().setDeletedMark(value);
					});
				Ui::show(std::move(box));
			},
		});

		builder.addButton({
			.id = u"arox/editedMark"_q,
			.title = tr::arox_EditedMarkText(),
			.st = &st::settingsButtonNoIcon,
			.label = AroxSettings::getInstance().editedMarkValue(),
			.onClick = [=] {
				auto box = Box<EditMarkBox>(
					tr::arox_EditedMarkText(),
					settings->editedMark(),
					tr::lng_edited(tr::now),
					[=](const QString &value) {
						AroxSettings::getInstance().setEditedMark(value);
					});
				Ui::show(std::move(box));
			},
		});
	}, AroxSettings::getInstance().replaceBottomInfoWithIconsValue()
		| rpl::map([](bool v) { return !v; }));

	arox.addSettingToggle({
		.id = u"arox/removeMessageTail"_q,
		.title = tr::arox_RemoveMessageTail(),
		.getter = &AroxSettings::removeMessageTail,
		.setter = &AroxSettings::setRemoveMessageTail,
	});

	arox.addSettingToggle({
		.id = u"arox/hideFastShare"_q,
		.altIds = { u"arox/hideShareButton"_q },
		.title = tr::arox_HideShareButton(),
		.getter = &AroxSettings::hideFastShare,
		.setter = &AroxSettings::setHideFastShare,
	});
	arox.addSettingToggle({
		.id = u"arox/simpleQuotesAndReplies"_q,
		.altIds = { u"arox/disableColorfulReplies"_q, u"arox/replyElements"_q },
		.title = tr::arox_SimpleQuotesAndReplies(),
		.getter = &AroxSettings::simpleQuotesAndReplies,
		.setter = &AroxSettings::setSimpleQuotesAndReplies,
	});

	const auto semiTransparent = arox.addSettingToggle({
		.id = u"arox/semiTransparentDeletedMessages"_q,
		.altIds = { u"arox/translucentDeletedMessages"_q },
		.title = tr::arox_SemiTransparentDeletedMessages(),
		.getter = &AroxSettings::semiTransparentDeletedMessages,
		.setter = &AroxSettings::setSemiTransparentDeletedMessages,
	});
	if (semiTransparent) {
		arox.addBetaBadge(semiTransparent);
	}

	arox.addSectionDivider();
}

void BuildWideMessagesMultiplier(
		SectionBuilder &builder,
		AroxSectionBuilder &arox,
		std::shared_ptr<PreviewState> previewState) {
	auto *settings = &AroxSettings::getInstance();

	constexpr auto kMinSize = 1.00;
	constexpr auto kStep = 0.05;

	const auto valueToIndex = [=](double value) {
		return static_cast<int>(std::round((value - kMinSize) / kStep));
	};

	const auto controller = builder.controller();
	arox.addSlider({
		.id = u"arox/messageBubbleRadius"_q,
		.title = tr::arox_MessageBubbleRadius(),
		.steps = 17,
		.current = settings->messageBubbleRadius(),
		.indexToValue = [](int index) { return index; },
		.onChanged = [=](int index) {
			if (previewState->widget) {
				previewState->widget->setBubbleRadius(index);
			}
		},
		.onFinalChanged = [=](int index) {
			if (previewState->widget) {
				previewState->widget->setBubbleRadius(index);
			}
			AroxSettings::getInstance().setMessageBubbleRadius(index);
			ShowRestartPrompt(controller);
		},
		.formatLabel = [](int index) {
			return QString::number(index);
		},
	});

	arox.addSectionDivider();

	arox.addSlider({
		.id = u"arox/wideMultiplier"_q,
		.title = tr::arox_SettingsWideMultiplier(),
		.steps = 61, // (4.00 - 1.00) / 0.05 + 1
		.current = valueToIndex(settings->wideMultiplier()),
		.indexToValue = [](int index) { return index; },
		.onChanged = nullptr,
		.onFinalChanged = [=](int index) {
			AroxSettings::getInstance().setWideMultiplier(
				kMinSize + index * kStep);
			ShowRestartPrompt(controller);
		},
		.formatLabel = [=](int index) {
			return QString::number(kMinSize + index * kStep, 'f', 2);
		},
	});

	builder.addSkip();
	builder.addDividerText(tr::arox_SettingsWideMultiplierDescription());
	builder.addSkip();
}

void BuildContextMenuElements(SectionBuilder &builder, AroxSectionBuilder &arox) {
	auto *settings = &AroxSettings::getInstance();

	builder.addSubsectionTitle(tr::arox_ContextMenuElementsHeader());

	const auto options = std::vector{
		tr::arox_SettingsContextMenuItemHidden(tr::now),
		tr::arox_SettingsContextMenuItemShown(tr::now),
		tr::arox_SettingsContextMenuItemExtended(tr::now),
	};

	arox.addChooseButton({
		.id = u"arox/showReactionsPanelInContextMenu"_q,
		.title = tr::arox_SettingsContextMenuReactionsPanel(),
		.boxTitle = tr::arox_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showReactionsPanelInContextMenu()),
		.options = options,
		.setter = [](int i) { AroxSettings::getInstance().setShowReactionsPanelInContextMenu(static_cast<ContextMenuVisibility>(i)); },
		.icon = { &st::menuIconReactions },
	});
	arox.addChooseButton({
		.id = u"arox/showViewsPanelInContextMenu"_q,
		.title = tr::arox_SettingsContextMenuViewsPanel(),
		.boxTitle = tr::arox_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showViewsPanelInContextMenu()),
		.options = options,
		.setter = [](int i) { AroxSettings::getInstance().setShowViewsPanelInContextMenu(static_cast<ContextMenuVisibility>(i)); },
		.icon = { &st::menuIconShowInChat },
	});
	arox.addChooseButton({
		.id = u"arox/showHideMessageInContextMenu"_q,
		.title = tr::arox_ContextHideMessage(),
		.boxTitle = tr::arox_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showHideMessageInContextMenu()),
		.options = options,
		.setter = [](int i) { AroxSettings::getInstance().setShowHideMessageInContextMenu(static_cast<ContextMenuVisibility>(i)); },
		.icon = { &st::menuIconClear },
	});
	arox.addChooseButton({
		.id = u"arox/showUserMessagesInContextMenu"_q,
		.title = tr::arox_UserMessagesMenuText(),
		.boxTitle = tr::arox_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showUserMessagesInContextMenu()),
		.options = options,
		.setter = [](int i) { AroxSettings::getInstance().setShowUserMessagesInContextMenu(static_cast<ContextMenuVisibility>(i)); },
		.icon = { &st::menuIconTTL },
	});
	arox.addChooseButton({
		.id = u"arox/showMessageDetailsInContextMenu"_q,
		.title = tr::arox_MessageDetailsPC(),
		.boxTitle = tr::arox_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showMessageDetailsInContextMenu()),
		.options = options,
		.setter = [](int i) { AroxSettings::getInstance().setShowMessageDetailsInContextMenu(static_cast<ContextMenuVisibility>(i)); },
		.icon = { &st::menuIconInfo },
	});
	arox.addChooseButton({
		.id = u"arox/showRepeatMessageInContextMenu"_q,
		.title = tr::arox_RepeatMessage(),
		.boxTitle = tr::arox_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showRepeatMessageInContextMenu()),
		.options = options,
		.setter = [](int i) { AroxSettings::getInstance().setShowRepeatMessageInContextMenu(static_cast<ContextMenuVisibility>(i)); },
		.icon = { &st::aroxRepeatMenuIcon },
	});
	if (settings->filtersEnabled()) {
		arox.addChooseButton({
			.id = u"arox/showAddFilterInContextMenu"_q,
			.title = tr::arox_RegexFilterQuickAdd(),
			.boxTitle = tr::arox_SettingsContextMenuTitle(),
			.initialSelection = static_cast<int>(settings->showAddFilterInContextMenu()),
			.options = options,
			.setter = [](int i) { AroxSettings::getInstance().setShowAddFilterInContextMenu(static_cast<ContextMenuVisibility>(i)); },
			.icon = { &st::menuIconAddToFolder },
		});
	}

	builder.addSkip();
	builder.addDividerText(tr::arox_SettingsContextMenuDescription());
	builder.addSkip();
}

void BuildMessageFieldElements(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle(tr::arox_MessageFieldElementsHeader());

	arox.addSettingToggle({
		.id = u"arox/showAttachButtonInMessageField"_q,
		.title = tr::arox_MessageFieldElementAttach(),
		.getter = &AroxSettings::showAttachButtonInMessageField,
		.setter = &AroxSettings::setShowAttachButtonInMessageField,
		.icon = { &st::messageFieldAttachIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showCommandsButtonInMessageField"_q,
		.title = tr::arox_MessageFieldElementCommands(),
		.getter = &AroxSettings::showCommandsButtonInMessageField,
		.setter = &AroxSettings::setShowCommandsButtonInMessageField,
		.icon = { &st::messageFieldCommandsIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showAutoDeleteButtonInMessageField"_q,
		.title = tr::arox_MessageFieldElementTTL(),
		.getter = &AroxSettings::showAutoDeleteButtonInMessageField,
		.setter = &AroxSettings::setShowAutoDeleteButtonInMessageField,
		.icon = { &st::messageFieldTTLIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showEmojiButtonInMessageField"_q,
		.title = tr::arox_MessageFieldElementEmoji(),
		.getter = &AroxSettings::showEmojiButtonInMessageField,
		.setter = &AroxSettings::setShowEmojiButtonInMessageField,
		.icon = { &st::messageFieldEmojiIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showMicrophoneButtonInMessageField"_q,
		.title = tr::arox_MessageFieldElementVoice(),
		.getter = &AroxSettings::showMicrophoneButtonInMessageField,
		.setter = &AroxSettings::setShowMicrophoneButtonInMessageField,
		.icon = { &st::messageFieldVoiceIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showGiftButtonInMessageField"_q,
		.title = tr::lng_profile_action_short_gift(),
		.getter = &AroxSettings::showGiftButtonInMessageField,
		.setter = &AroxSettings::setShowGiftButtonInMessageField,
		.icon = { &st::settingsButtonIconGift },
	});
	arox.addSettingToggle({
		.id = u"arox/showAiEditorButtonInMessageField"_q,
		.title = tr::lng_ai_compose_title(),
		.getter = &AroxSettings::showAiEditorButtonInMessageField,
		.setter = &AroxSettings::setShowAiEditorButtonInMessageField,
		.icon = { &st::messageFieldCocoonAiIcon },
	});

	arox.addSectionDivider();
}

void BuildMessageFieldPopups(SectionBuilder &builder, AroxSectionBuilder &arox) {
	builder.addSubsectionTitle(tr::arox_MessageFieldPopupsHeader());

	arox.addSettingToggle({
		.id = u"arox/showAttachPopup"_q,
		.title = tr::arox_MessageFieldElementAttach(),
		.getter = &AroxSettings::showAttachPopup,
		.setter = &AroxSettings::setShowAttachPopup,
		.icon = { &st::messageFieldAttachIcon },
	});
	arox.addSettingToggle({
		.id = u"arox/showEmojiPopup"_q,
		.title = tr::arox_MessageFieldElementEmoji(),
		.getter = &AroxSettings::showEmojiPopup,
		.setter = &AroxSettings::setShowEmojiPopup,
		.icon = { &st::messageFieldEmojiIcon },
	});
}

const auto kMeta = BuildHelper({
	.id = AroxChats::Id(),
	.parentId = AroxMain::Id(),
	.title = &tr::arox_CategoryChats,
	.icon = &st::menuIconChatBubble,
}, [](SectionBuilder &builder) {
	auto arox = AroxSectionBuilder(builder);
	const auto previewState = std::make_shared<PreviewState>();

	builder.addSkip();
	BuildStickersAndEmoji(builder, arox);
	BuildGroupsAndChannels(builder, arox);
	BuildMarks(builder, arox, previewState);
	BuildWideMessagesMultiplier(builder, arox, previewState);
	BuildContextMenuElements(builder, arox);
	BuildMessageFieldElements(builder, arox);
	BuildMessageFieldPopups(builder, arox);
	builder.addSkip();
});

} // namespace

rpl::producer<QString> AroxChats::title() {
	return tr::arox_CategoryChats();
}

AroxChats::AroxChats(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void AroxChats::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type AroxChatsId() {
	return AroxChats::Id();
}

} // namespace Settings
