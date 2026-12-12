# Плагины GriefTool — архив

Архив собран 12.12.2026 из папки с плагинами проекта.

`plugins-latest.zip` — 18 файлов (73 МБ): только последние версии плагинов,
которые я собрал и починил. Список и проверки — в `README-latest.txt` внутри.

- `grieftool-plugins-part1.zip` — 13 файлов (59 МБ)
- `grieftool-plugins-part2.zip` — 17 файлов (59 МБ)

Каждый архив меньше 100 МБ, потому что GitHub не принимает файл больше 100 МБ.

## Список файлов

Part 1: FAdminAuth, GTAdminAuth-1.0.0, GTAuction-1.5.0,
GTChat-1.0.0, GTClans-2.0.1, GTGrant-1.2.0, GTPirate-1.0.0, GTQuest-1.0.0,
GTSite-1.0.1, GTSite-1.0.2, GTWinTop-1.0.1, SoClans-1.6-1.21.11, StrictDonate.

Part 2: BattlePass-4.4.7-gt3-offline, FEvent-1.0-SNAPSHOT, FUserDonate-1.0,
GTChat-1.0.1, GTChat-1.0.2, GTClans-3.0.0, GTContract-1.0.0, GTDeath-1.0.0,
GTEnderChest-1.0.0, GTEvent-1.0.0, GTLottery-1.0.1, GTRelog-1.0.2,
GTSite-1.0.0, GTUserDonate-1.0.0, GTYouTube-1.0.0, hsWinTop-1.0.0-RC1,
hsanchor-1.1.

## Якоря (hsAnchor)

Ставьте оригинальный `hsanchor-1.1.jar` из Part 2. Команды: `/hsanchor give`,
`/hsanchor reload`, права `hsanchor.admin/place/use`.

Переименованную сборку `GTAnchor-1.0.1.jar` я убрал: это тот же код с другим
пакетом, новых функций в ней нет.

## Что не вошло

`GTRelog-1.0.1.jar` заражён. Его нет ни в одном архиве. Подробности в
`SECURITY-SCAN.md`.

Перед установкой удалите старый `GTRelog-1.0.1.jar` с сервера и поставьте
`GTRelog-1.0.2.jar`.
