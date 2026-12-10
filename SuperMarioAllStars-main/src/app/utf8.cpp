#include "app/canvas.h"
#include <unordered_map>
#include <utility>

namespace {
const std::unordered_map<std::string, std::string>& ruUi() {
  static const std::unordered_map<std::string, std::string> table = {
    {"Yes","Да"},
    {"No","Нет"},
    {"Options","Настройки"},
    {"Achievements","Достижения"},
    {"Music Player","Музыкальный проигрыватель"},
    {"Credits","Авторы"},
    {"Quit","Выход"},
    {"Starring Mario & Luigi","В главных ролях Марио и Луиджи"},
    {"Starring Mario, Luigi, Toad & Peach","В главных ролях Марио, Луиджи, Тоад и Пич"},
    {"For Super Players","Для настоящих мастеров"},
    {"Four Super Mario classics on one cartridge","Четыре классические игры Super Mario на одном картридже"},
    {"ROM not found","ROM не найден"},
    {"Preview paused","Предпросмотр приостановлен"},
    {"ROM not found - see the game cards","ROM не найден — см. карточки игр"},
    {"Super Mario All-Stars ROM found","Найден ROM Super Mario All-Stars"},
    {"New Game","Новая игра"},
    {"Press Back for the menu","Нажмите Back, чтобы открыть меню"},
    {"Hold Back for the menu","Удерживайте Back, чтобы открыть меню"},
    {"Press Select or Esc for the menu","Нажмите Select или Esc, чтобы открыть меню"},
    {"Hold Select or press Esc for the menu","Удерживайте Select или нажмите Esc, чтобы открыть меню"},
    {"Quit?","Выйти?"},
    {"Paused","Пауза"},
    {"Resume","Продолжить"},
    {"Return to the game.","Вернуться к игре."},
    {"Press Select In Game","Нажатие Select в игре"},
    {"Save states","Быстрые сохранения"},
    {"Save State","Сохранить состояние"},
    {"Load State","Загрузить состояние"},
    {"Game","Игра"},
    {"Off (achievements on)","Выкл. (достижения включены)"},
    {"Level Select","Выбор уровня"},
    {"Cheats","Читы"},
    {"Sound Select","Выбор звука"},
    {"System","Система"},
    {"Take Screenshot","Снимок экрана"},
    {"Reset Game","Перезапустить игру"},
    {"Reset the game?","Перезапустить игру?"},
    {"Return to Launcher","Вернуться в главное меню"},
    {"Return to the launcher?","Вернуться в главное меню?"},
    {"Quit to Desktop","Выйти"},
    {"Quit to desktop?","Выйти из игры?"},
    {"Save your settings and exit.","Сохранить настройки и выйти."},
    {"Display","Экран"},
    {"Graphics","Графика"},
    {"Colour","Цвет"},
    {"Audio","Звук"},
    {"Controls","Управление"},
    {"Menu Style","Стиль меню"},
    {"Storybook","Книжный"},
    {"Retro","Ретро"},
    {"Themed Dark","Тёмный"},
    {"Classic","Классический"},
    {"Launcher","Главное меню"},
    {"Launcher Shows","Что показывать в главном меню"},
    {"The Four Games","Четыре игры"},
    {"Game Covers","Обложки игр"},
    {"Cover Shape","Форма обложки"},
    {"Fill the Frame","Заполнить рамку"},
    {"Whole Cover","Вся обложка"},
    {"Custom Background","Свой фон"},
    {"Choose Background","Выбрать фон"},
    {"Create Covers Folder","Создать папку обложек"},
    {"Open Covers Folder","Открыть папку обложек"},
    {"Updates","Обновления"},
    {"Check for Updates","Проверить обновления"},
    {"Get Version","Загрузить версию"},
    {"Check Now","Проверить сейчас"},
    {"Checking...","Проверка..."},
    {"Checking for updates...","Проверка обновлений..."},
    {"Update available: v","Доступно обновление: v"},
    {"You have the latest version (","У вас установлена последняя версия ("},
    {"Gameplay","Игровой процесс"},
    {"NES Brick Bounce","Отскок от кирпичей как в NES"},
    {"Multiplayer","Многопользовательская игра"},
    {"Two-Player Co-op","Кооператив на двоих"},
    {"Speed","Скорость"},
    {"Fast Forward","Ускорение"},
    {"Rewind","Перемотка назад"},
    {"Hotkeys","Быстрые кнопки"},
    {"Display Mode","Режим отображения"},
    {"Windowed","В окне"},
    {"Borderless Fullscreen","Полноэкранный без рамки"},
    {"Exclusive Fullscreen","Полноэкранный эксклюзивный"},
    {"Primary","Основной"},
    {"Monitor","Монитор"},
    {"Window Size","Размер окна"},
    {"Aspect Ratio","Соотношение сторон"},
    {"4:3 (Original)","4:3 (оригинал)"},
    {"16:10 Widescreen","16:10 (широкий экран)"},
    {"16:9 Widescreen","16:9 (широкий экран)"},
    {"21:9 Ultrawide","21:9 (ультраширокий экран)"},
    {"Auto (Fill Display)","Авто (по размеру экрана)"},
    {"Pixel Shape","Форма пикселя"},
    {"CRT (8:7, as on a TV)","ЭЛТ (8:7, как на телевизоре)"},
    {"Square (1:1)","Квадрат (1:1)"},
    {"Scaling","Масштабирование"},
    {"Fit","По размеру"},
    {"Integer (Pixel Perfect)","Целочисленный (пиксель в пиксель)"},
    {"Stretch","Растянуть"},
    {"Re-anchor HUD","Переместить HUD к краям"},
    {"Dim Wrap-Around Sides","Затемнять боковые области"},
    {"Widescreen Enemies","Враги на широком экране"},
    {"Original Timing","Оригинальное поведение"},
    {"Active In Full View","Активны во всей видимой области"},
    {"Side Borders","Боковые поля"},
    {"Black","Чёрный"},
    {"Blurred Game","Размытая игра"},
    {"Dark Frame","Тёмная рамка"},
    {"VSync","Вертикальная синхронизация"},
    {"On","Вкл."},
    {"Off","Выкл."},
    {"Black Frame Insertion","Вставка чёрного кадра"},
    {"High Frame Rate","Высокая частота кадров"},
    {"Show FPS","Показывать FPS"},
    {"Filter","Фильтр"},
    {"Nearest (Sharp Pixels)","Ближайший (чёткие пиксели)"},
    {"Sharp Bilinear","Чёткая билинейная фильтрация"},
    {"Smooth (Bilinear)","Сглаживание (билинейная)"},
    {"CRT Scanlines","Строки ЭЛТ"},
    {"CRT Aperture Grille","Апертурная решётка ЭЛТ"},
    {"LCD Grid","Сетка LCD"},
    {"Slang Shader","Шейдер Slang"},
    {"Scanline / Effect Strength","Сила эффекта / строк"},
    {"Screen Curvature","Кривизна экрана"},
    {"Remove Sprite Limit","Снять ограничение спрайтов"},
    {"Colour Profile","Цветовой профиль"},
    {"Original","Оригинал"},
    {"Vivid","Яркий"},
    {"CRT Television","Телевизор с ЭЛТ"},
    {"Muted","Приглушённый"},
    {"Greyscale","Оттенки серого"},
    {"Sepia","Сепия"},
    {"Pocket (Green)","Портативная консоль (зелёный)"},
    {"Virtual (Red)","Виртуальная консоль (красный)"},
    {"Night (Warm)","Ночной (тёплый)"},
    {"Console Accurate","Точная передача цветов консоли"},
    {"Mario's Colours","Цвета Марио"},
    {"Classic NES","Классические цвета NES"},
    {"Fire","Огненный"},
    {"Ice","Ледяной"},
    {"Shadow","Теневой"},
    {"Gold","Золотой"},
    {"Forest","Лесной"},
    {"Ocean","Океанический"},
    {"Luigi's Colours","Цвета Луиджи"},
    {"Brightness","Яркость"},
    {"Contrast","Контрастность"},
    {"Saturation","Насыщенность"},
    {"Gamma","Гамма"},
    {"Colour Temperature","Цветовая температура"},
    {"Colour Vision Assist","Коррекция цветовосприятия"},
    {"Protanopia","Протанопия"},
    {"Deuteranopia","Дейтеранопия"},
    {"Tritanopia","Тританопия"},
    {"Reset Picture Settings","Сбросить настройки изображения"},
    {"Volume","Громкость"},
    {"Music Volume","Громкость музыки"},
    {"Sound Effects Volume","Громкость эффектов"},
    {"Latency","Задержка"},
    {"Mute When Unfocused","Отключать звук в фоне"},
    {"Custom Soundtrack (MSU-1)","Свой саундтрек (MSU-1)"},
    {"Music Pack","Музыкальный набор"},
    {"Restart With This Pack","Перезапустить с этим набором"},
    {"Restart the game with this music?","Перезапустить игру с этой музыкой?"},
    {"Music Pack Volume","Громкость музыкального набора"},
    {"Create MSU-1 Folder","Создать папку MSU-1"},
    {"Open MSU-1 Folder","Открыть папку MSU-1"},
    {"Player 1 Keyboard","Клавиатура игрока 1"},
    {"Player 1 Joypad","Геймпад игрока 1"},
    {"Player 2 Keyboard","Клавиатура игрока 2"},
    {"Player 2 Joypad","Геймпад игрока 2"},
    {"Player 1 Uses","Игрок 1 использует"},
    {"Player 2 Uses","Игрок 2 использует"},
    {"Select Button","Кнопка Select"},
    {"Opens Menu","Открывает меню"},
    {"Tap: Game Select  -  Hold: Menu","Нажатие: выбор игры — удержание: меню"},
    {"Menu Buttons","Кнопки меню"},
    {"Bottom Confirms","Нижняя кнопка — подтвердить"},
    {"Right Confirms","Правая кнопка — подтвердить"},
    {"Stick Deadzone","Мёртвая зона стика"},
    {"Touch screen","Сенсорный экран"},
    {"On-Screen Controls","Экранные кнопки"},
    {"While Touching","При касании"},
    {"Always","Всегда"},
    {"Never","Никогда"},
    {"Controls Opacity","Прозрачность кнопок"},
    {"Restore Default Controls","Восстановить управление по умолчанию"},
    {"Controls reset","Настройки управления сброшены."},
    {"No cheats available.","Читы недоступны."},
    {"Disable All Cheats","Отключить все читы"},
    {"Level select is not available.","Выбор уровня недоступен."},
    {"Character","Персонаж"},
    {"Players","Игроки"},
    {"Co-op","Кооператив"},
    {"Empty","Пусто"},
    {"Loading","Загрузка"},
    {"Loading...","Загрузка..."},
    {"All-Stars Title","Заставка All-Stars"},
    {"Game Select","Выбор игры"},
    {"Super Mario Bros. Title","Заставка Super Mario Bros."},
    {"The Lost Levels Title","Заставка The Lost Levels"},
    {"Overworld","Поверхность"},
    {"Underground","Подземелье"},
    {"Underwater","Под водой"},
    {"Castle","Замок"},
    {"Coin Heaven","Небо монет"},
    {"Starman","Звезда"},
    {"Pipe Intro","Вход в трубу"},
    {"Course Clear","Уровень пройден"},
    {"World Clear","Мир пройден"},
    {"Castle Clear (Toad)","Замок пройден (Тоад)"},
    {"Castle Clear (Princess)","Замок пройден (принцесса)"},
    {"Lose a Life","Потеря жизни"},
    {"Game Over","Конец игры"},
    {"Ending (Super Mario Bros.)","Концовка (Super Mario Bros.)"},
    {"Ending (The Lost Levels)","Концовка (The Lost Levels)"},
    {"Ending (Full Length)","Полная концовка"},
    {"Title Theme","Тема заставки"},
    {"Character Select","Выбор персонажа"},
    {"Subspace","Подпространство"},
    {"Boss","Босс"},
    {"Wart","Ворт"},
    {"Item Get / 1-Up","Получение предмета / 1-UP"},
    {"Boss Defeated","Босс побеждён"},
    {"Level Clear","Уровень пройден"},
    {"Warp","Телепортация"},
    {"Short Fanfare","Короткая фанфара"},
    {"Ending","Концовка"},
    {"Title","Заставка"},
    {"Battle Game","Боевая игра"},
    {"Athletic","Спортивный уровень"},
    {"Fortress","Крепость"},
    {"Airship","Дирижабль"},
    {"King's Throne Room","Тронный зал короля"},
    {"Hammer Bros. Battle","Бой с братьями-черепахами"},
    {"Koopaling Battle","Бой с Купалингом"},
    {"Final Battle","Финальная битва"},
    {"P-Switch","P-переключатель"},
    {"Victory","Победа"},
    {"Royal Fanfare","Королевская фанфара"},
    {"Flute Fanfare","Фанфара флейты"},
    {"World 1: Grass Land","Мир 1: Травяная страна"},
    {"World 2: Desert Land","Мир 2: Пустынная страна"},
    {"World 3: Water Land","Мир 3: Водная страна"},
    {"World 4: Giant Land","Мир 4: Страна великанов"},
    {"World 5: Sky Land","Мир 5: Небесная страна"},
    {"World 6: Ice Land","Мир 6: Ледяная страна"},
    {"World 7: Pipe Land","Мир 7: Страна труб"},
    {"World 8: Dark Land","Мир 8: Тёмная страна"},
    {"Warp Zone","Зона телепортации"},
    {"Toad House","Дом Тоада"},
    {"Spade Bonus Game","Бонусная игра «Пики»"},
    {"Music Box","Музыкальная шкатулка"},
    {"All-Stars Menu","Меню All-Stars"},
    {"Nothing playing","Ничего не воспроизводится"},
    {"Collection","Коллекция"},
    {"After a Track","После окончания трека"},
    {"Stop","Остановить"},
    {"Repeat","Повторять"},
    {"Play Next","Следующий трек"},
    {"Tracks","Дорожки"},
    {"Loops","Зацикливается"},
    {"Plays once","Воспроизводится один раз"},
    {"Sound Bank","Звуковой банк"},
    {"Sound Effect A","Звуковой эффект A"},
    {"Sound Effect B","Звуковой эффект B"},
    {"Sound Effect C","Звуковой эффект C"},
    {"Enter","Enter"},
    {"Space","Пробел"},
    {"Left","Влево"},
    {"Right","Вправо"},
    {"Up","Вверх"},
    {"Down","Вниз"},
    {"Start","Старт"},
    {"Select","Выбор"},
    {"Fullscreen","Полный экран"},
    {"Screenshot","Снимок экрана"},
    {"View/Select","Просмотр / Выбор"},
    {"Menu/Start","Меню / Старт"},
    {"L-Stick Press","Нажатие левого стика"},
    {"R-Stick Press","Нажатие правого стика"},
    {"D-Pad Up","Крестовина вверх"},
    {"D-Pad Down","Крестовина вниз"},
    {"D-Pad Left","Крестовина влево"},
    {"D-Pad Right","Крестовина вправо"},
    {"Export to CSV","Экспорт в CSV"},
    {"Export failed: ","Не удалось экспортировать: "},
    {"Screenshot saved","Снимок экрана сохранён"},
    {"Screenshot failed","Не удалось сделать снимок экрана"},
    {"Saving game progress failed","Не удалось сохранить игровой прогресс"},
    {"Could not save game progress (is the disk full?)","Не удалось сохранить игровой прогресс (диск заполнен?)"},
    {"Open Patreon in your browser","Открыта страница Patreon в браузере"},
    {"Visit it on a phone or a computer.","Откройте ссылку на телефоне или компьютере."},
    {"Wrong Castle","Ложный замок"},
    {"Defeat the false Bowser at the end of World 1.","Победите поддельного Боузера в конце мира 1."},
    {"Castle Crasher","Покоритель замков"},
    {"Clear the castle of every world.","Пройдите замки всех миров."},
    {"Thank You Mario!","Спасибо, Марио!"},
    {"Rescue the Princess in World 8-4.","Спасите принцессу в мире 8-4."},
    {"The Long Way Round","Долгий путь"},
    {"Finish the game from World 1-1 without using a warp zone.","Пройдите игру с мира 1-1, не пользуясь зонами телепортации."},
    {"Shortcut","Короткий путь"},
    {"Travel through a warp zone.","Воспользуйтесь зоной телепортации."},
    {"Top of the Pole","На самой вершине"},
    {"Grab a flagpole at the very top for 5000 points.","Коснитесь флагштока на самой вершине и получите 5000 очков."},
    {"Fireworks Show","Фейерверк"},
    {"Finish a level to a fireworks display.","Завершите уровень запуском фейерверка."},
    {"Climb a vine up to a hidden area.","Поднимитесь по лиане в скрытую область."},
    {"Pocket Change","Карманная мелочь"},
    {"Collect 100 coins for an extra life.","Соберите 100 монет и получите дополнительную жизнь."},
    {"Not a Scratch","Ни царапины"},
    {"Clear a castle without getting hurt.","Пройдите замок, не получив урона."},
    {"Star Power","Сила звезды"},
    {"Defeat 5 enemies with one Starman.","Победите 5 врагов с помощью одной звезды."},
    {"Lives to Spare","Запас жизней"},
    {"Have 20 lives at once.","Одновременно имейте 20 жизней."},
    {"Player Two","Второй игрок"},
    {"Finish a level as Luigi.","Завершите уровень за Луиджи."},
    {"Speedy Plumber","Скоростной водопроводчик"},
    {"Finish World 1-1 with 300 or more on the clock.","Завершите мир 1-1, когда на таймере останется не менее 300."},
    {"Six Figures","Шесть цифр"},
    {"Score 100,000 points.","Наберите 100 000 очков."},
    {"Fired Up","С огоньком"},
    {"Grab a Fire Flower.","Подберите огненный цветок."},
    {"Express to World 8","Экспресс в мир 8"},
    {"Warp straight to World 8.","Телепортируйтесь сразу в мир 8."},
    {"Bro Down","Разборка с братцем"},
    {"Defeat a Hammer Bro.","Победите брата-черепаху с молотом."},
    {"Barbecue Bowser","Боузер на гриле"},
    {"Defeat Bowser with fireballs instead of the axe.","Победите Боузера огненными шарами, а не топором."},
    {"Goomba Stomper","Губитель Гумб"},
    {"Defeat 100 enemies.","Победите 100 врагов."},
    {"Same Old Story","Всё та же история"},
    {"Clear the castle of World 1.","Пройдите замок мира 1."},
    {"Lost No More","Потерянные найдены"},
    {"Clear the castles of Worlds 1 to 8.","Пройдите замки миров с 1 по 8."},
    {"Peach Found","Пич найдена"},
    {"Secret World 9","Секретный мир 9"},
    {"Reach World 9 by finishing the game without a warp zone.","Доберитесь до мира 9, пройдя игру без использования зон телепортации."},
    {"The Very End","Самый конец"},
    {"Clear the castle of World D.","Пройдите замок мира D."},
    {"Warp Ahead","Вперёд через телепорт"},
    {"Travel forward through a warp zone.","Переместитесь вперёд через зону телепортации."},
    {"Wrong Way!","Не туда!"},
    {"Get sent back by a warp zone.","Попадите назад из-за зоны телепортации."},
    {"Lofty Leap","Высокий прыжок"},
    {"Celebration","Праздник"},
    {"Cloud Nine","На седьмом небе"},
    {"Coin Purse","Кошелёк с монетами"},
    {"Lost but Unharmed","Потерян, но цел"},
    {"Shooting Star","Падающая звезда"},
    {"No Time to Lose","Время не ждёт"},
    {"Hot Stuff","Горячая штучка"},
    {"Brother Beater","Победитель братьев"},
    {"Green Machine","Зелёная машина"},
    {"Clear a castle in the LUIGI GAME.","Пройдите замок в режиме LUIGI GAME."},
    {"Bowser Flambé","Боузер фламбе"},
    {"Lost Legion","Легион потерянных"},
    {"Bomb Squad","Отряд бомбардировщиков"},
    {"Defeat Mouser in World 1.","Победите Маузера в мире 1."},
    {"Snake Charmer","Заклинатель змей"},
    {"Defeat Tryclyde in World 2.","Победите Трайклайда в мире 2."},
    {"Cat and Mouser","Кошки-мышки"},
    {"Defeat Mouser again in World 3.","Снова победите Маузера в мире 3."},
    {"Cool Customer","Хладнокровный"},
    {"Defeat Fryguy in World 4.","Победите Фрайгая в мире 4."},
    {"Rock Lobster","Скальный омар"},
    {"Defeat Clawgrip in World 5.","Победите Клоугрипа в мире 5."},
    {"Heads Will Roll","Головы полетят"},
    {"Defeat Tryclyde again in World 6.","Снова победите Трайклайда в мире 6."},
    {"Wake Up!","Проснись!"},
    {"Defeat Wart and free Subcon.","Победите Ворта и освободите Субкон."},
    {"Dream Team","Команда мечты"},
    {"Clear a level with each of the four heroes.","Завершите уровень каждым из четырёх героев."},
    {"Untouchable","Неуязвимый"},
    {"Clear a level without getting hurt.","Пройдите уровень, не получив урона."},
    {"Jackpot","Джекпот"},
    {"Win an extra life at the Bonus Chance.","Выиграйте дополнительную жизнь в бонусной игре."},
    {"Full of Heart","Полон сердец"},
    {"Have four hearts of health.","Имейте четыре сердца здоровья."},
    {"Mushroom Hunter","Охотник за грибами"},
    {"Find a mushroom in Subspace.","Найдите гриб в Подпространстве."},
    {"Collect five cherries and catch the Starman.","Соберите пять вишен и поймайте звезду."},
    {"Down the Jar","Вниз по кувшину"},
    {"Warp ahead through a jar.","Переместитесь вперёд через банку."},
    {"POW!","БАХ!"},
    {"Defeat three enemies at once.","Победите трёх врагов одновременно."},
    {"Extra Lives","Дополнительные жизни"},
    {"Have 10 lives at once.","Одновременно имейте 10 жизней."},
    {"Through the Door","Через дверь"},
    {"Enter Subspace.","Войдите в Подпространство."},
    {"Phanto Menace","Угроза Фанто"},
    {"Pick up a key and wake a Phanto.","Подберите ключ и разбудите Фанто."},
    {"Egg Return","Возвращение яйца"},
    {"Defeat Birdo.","Победите Бирдо."},
    {"Veggie Tales","Овощной подвиг"},
    {"Royal Rescue","Королевское спасение"},
    {"Defeat a Koopaling and return a king's wand.","Победите Купалинга и верните королевский жезл."},
    {"All the King's Wands","Все королевские жезлы"},
    {"Return the wands of all seven kings.","Верните жезлы всех семи королей."},
    {"Dark Land","Тёмная страна"},
    {"Reach World 8.","Доберитесь до мира 8."},
    {"The End of Bowser","Конец Боузера"},
    {"Defeat Bowser and rescue the Princess.","Победите Боузера и спасите принцессу."},
    {"Warp Whistle","Свисток телепортации"},
    {"Blow a warp whistle to reach the Warp Zone.","Используйте свисток телепортации, чтобы попасть в зону телепортации."},
    {"Frog Prince","Принц-лягушка"},
    {"Wear the Frog Suit.","Наденьте костюм лягушки."},
    {"Tanooki Time","Время Тануки"},
    {"Wear the Tanooki Suit.","Наденьте костюм Тануки."},
    {"Hammer Time","Время молота"},
    {"Wear the Hammer Suit.","Наденьте костюм с молотом."},
    {"Wings of Wonder","Крылья чуда"},
    {"Fly with a P-Wing.","Полетайте с помощью P-крыла."},
    {"Full House","Полный набор"},
    {"Collect three matching cards at the goal.","Соберите три одинаковые карточки у финиша."},
    {"Five-Up","Пять дополнительных жизней"},
    {"Collect three Star cards at the goal.","Соберите три карточки со звёздами у финиша."},
    {"Coin Hoard","Клад монет"},
    {"Packed Inventory","Полный инвентарь"},
    {"Fill all 28 item slots.","Заполните все 28 ячеек инвентаря."},
    {"Toad's Treasure","Сокровище Тоада"},
    {"Open a chest in a Toad House.","Откройте сундук в доме Тоада."},
    {"Seven Figures","Семизначный счёт"},
    {"Score 1,000,000 points in one game (a game over resets the score).","Наберите 1 000 000 очков за одну игру (после Game Over счёт обнуляется)."},
    {"Lives Galore","Жизней хоть отбавляй"},
    {"Have 99 lives.","Имейте 99 жизней."},
    {"Stone Cold","Окаменение"},
    {"Turn to stone in the Tanooki Suit.","Превратитесь в камень в костюме Тануки."},
    {"If the Shoe Fits","Если башмачок впору"},
    {"Hop into Kuribo's Shoe.","Запрыгните в башмак Курибо."},
    {"Lullaby","Колыбельная"},
    {"Use a Music Box on the map.","Используйте музыкальную шкатулку на карте мира."},
    {"Rock Breaker","Крушитель скал"},
    {"Smash a rock on the map with a Hammer.","Разбейте молотом камень на карте мира."},
    {"Koopa Krusher","Крушитель Купа"},
    {"All-Star","Звезда All-Stars"},
    {"Finish all four games.","Завершите все четыре игры."},
    {"Completionist","Собиратель достижений"},
    {"Unlock every other achievement.","Откройте все остальные достижения."},
    {"Send the controller's Select button to the game, e.g. while paused to open the All-Stars save menu.","Передать игре нажатие Select на геймпаде — например, чтобы открыть меню сохранений All-Stars на паузе."},
    {"Choose the save-state slot (","Выберите слот быстрого сохранения ("},
    {" saves, "," сохранений, "},
    {" loads in game)."," загрузок в игре)."},
    {"Start this game again from its save files, as at power-on.","Запустить эту игру заново из файлов сохранения, как при включении."},
    {"Back to its save files. Progress is kept only if the game saved it.","Вернуться к файлам сохранения. Прогресс сохранится, только если игра успела его записать."},
    {"Leave this game for the launcher, to pick another.","Выйти из этой игры в главное меню, чтобы выбрать другую."},
    {"The game starts again from its title. Progress since your last save is lost.","Игра начнётся заново с заставки. Прогресс после последнего сохранения будет потерян."},
    {"Press a button for \"%s\"%s  (wait to cancel)  %d","Нажмите кнопку для «%s»%s  (ожидание отмены)  %d"},
    {"Press a %s for \"%s\"  (Esc to cancel, Delete to clear)  %d","Нажмите кнопку %s для «%s»  (Esc — отмена, Delete — очистить)  %d"},
    {"controller button","кнопка геймпада"},
    {"key","клавиша"},
    {" (used with Back held)"," (при удержании Back)"},
    {"Fast forward and rewind are off while achievements are on (Options > Achievements)","Ускорение и перемотка отключены, пока включены достижения (Настройки > Достижения)."},
    {"Achievements count from your next Reset Game","Достижения будут засчитываться со следующего перезапуска игры."},
    {"To keep them fair, while achievements are on","Чтобы достижения оставались честными, при их включении:"},
    {"Rescue princesses, defeat the bosses, find secrets and pull off tricky moves.","Спасайте принцесс, побеждайте боссов, находите секреты и выполняйте сложные приёмы."},
    {"Cheats, Level Select, Fast Forward and Rewind are switched off.","Читы, выбор уровня, ускорение и перемотка отключены."},
    {"Save states still work. Turn achievements off any time in Options.","Быстрые сохранения продолжают работать. Достижения можно отключить в настройках."},
    {"Play with achievements","Играть с достижениями"},
    {"Turn achievements off","Отключить достижения"},
    {"Turn achievements off?","Отключить достижения?"},
    {"This port contains no game data: it runs from your own ROM.","В этом порте нет игровых данных: для запуска используется ваш собственный ROM."},
    {"Super Mario All-Stars is © Nintendo.","Super Mario All-Stars — собственность Nintendo."},
    {"Put PNG or JPG pictures in a covers folder beside the .xex: smb1, lostlevels, smb2, smb3 and allstars (the single card), and background.","Поместите изображения PNG или JPG в папку covers рядом с XEX: smb1, lostlevels, smb2, smb3, allstars (общая карточка) и background."},
    {"Once a day the launcher looks up the latest release on GitHub (nothing about you or your game is sent) and shows a badge when there's a newer version than this one (","Раз в день главное меню проверяет последнюю версию на GitHub (данные о вас и игре не отправляются) и показывает значок, если доступна более новая версия ("},
    {"Opens its page on GitHub, where it can be downloaded. Your saves and settings carry over.","Открывает страницу версии на GitHub, откуда её можно скачать. Сохранения и настройки сохраняются."},
    {"Looks up the latest release on GitHub now. This is version ","Проверяет последнюю версию на GitHub. Текущая версия — "},
    {"Fill the Frame: the cover fills its card's square frame, its edges trimmed (a tall box's mostly from the bottom). Whole Cover: all of it, with dark bars beside a tall one.","Заполнить рамку: обложка занимает всю карточку, края обрезаются (у вертикальной обложки преимущественно снизу). Вся обложка: изображение целиком, по бокам вертикальной обложки остаются тёмные полосы."},
    {"The launcher's background is your own picture, filling the screen. ","Фон главного меню заменяется вашим изображением, которое заполняет весь экран. "},
    {"Choose each picture below (PNG or JPG).","Выберите изображения ниже (PNG или JPG)."},
    {"Put a pack in its own folder in the msu folder: its MSU-1 patch (.bps or .ips) and its tracks (.pcm), then come back here.","Поместите каждый набор в отдельную папку внутри msu: патч MSU-1 (.bps или .ips) и дорожки (.pcm), затем вернитесь сюда."},
    {"A pack is a folder in the msu folder: its MSU-1 patch (.bps or .ips) and tracks (.pcm).","Набор — это папка внутри msu с патчем MSU-1 (.bps или .ips) и дорожками (.pcm)."},
    {"Music pack's songs (chosen in Options > Audio), or the originals. Songs the pack doesn't have play the original.","Музыка из набора (выбранного в Настройки > Звук) или оригинальные композиции. Отсутствующие в наборе треки воспроизводятся в оригинале."},
    {"Play Next moves on when a song ends (looping songs after 2 minutes).","«Следующий трек» переключает композицию по окончании (зацикленные треки — через 2 минуты)."},
    {"Left/Right choose a number, Enter plays it.","Влево/вправо — выбрать номер, Enter — воспроизвести."},
    {"Jump and skid sounds (Enter plays).","Звуки прыжка и торможения (Enter — воспроизвести)."},
    {"Effects on channel A (Enter plays).","Эффекты канала A (Enter — воспроизвести)."},
    {"Effects on channel C (Enter plays).","Эффекты канала C (Enter — воспроизвести)."},
    {"Q / E or LB / RB switch collection","Q / E или LB / RB — сменить коллекцию"},
    {"Classic sound test: play any music number and sound effect.","Классический тест звука: воспроизведение любой музыки и звукового эффекта."},
    {"Music","Музыка"},
    {"0% turns the music off and keeps the sound effects.","При 0% музыка отключается, звуковые эффекты остаются."},
    {"0% turns them off and keeps the music.","При 0% эффекты отключаются, музыка остаётся."},
    {"Lower values respond faster; raise it if you hear crackling.","При меньшем значении отклик быстрее; увеличьте его, если слышны потрескивания."},
    {"The menu's colour over the launcher: the chosen card's game, gold on the buttons.","Цвет меню соответствует выбранной игре; кнопки выделены золотым."},
    {"Select each picture below (PNG or JPG).","Выберите каждое изображение ниже (PNG или JPG)."},
    {"Where your covers and background go.","Папка для обложек и фонового изображения."},
    {"Where music packs go: one folder per pack.","Папка для наборов музыки: отдельная папка для каждого набора."},
    {"Back","Назад"},
    {"Menu","Меню"},
    {"Save","Сохранить"},
    {"Load","Загрузить"},
    {"Short Jingle 1","Короткая мелодия 1"},
    {"Short Jingle 2","Короткая мелодия 2"},
    {"Short Jingle 3","Короткая мелодия 3"},
    {"World 5: Upper Sky","Мир 5: Верхние небеса"},
    {"Super Mario Bros. & The Lost Levels","Super Mario Bros. и The Lost Levels"},
    {"Super Mario Bros. 3: World Maps","Super Mario Bros. 3: карты миров"},
    {"Super Mario Bros. 3: Courses","Super Mario Bros. 3: уровни"},
    {"Super Mario Bros. 2","Super Mario Bros. 2"},
    {"Tryclyde","Трайклайд"},
    {"Fryguy","Фрайгай"},
    {"1 Player","1 игрок"},
    {"1-2 Players","1–2 игрока"},
    {"Starting…","Запуск…"},
    {"Click here to choose your ROM, or put","Выберите здесь ROM или поместите файл"},
    {"Super Mario All-Stars (USA).sfc in a","Super Mario All-Stars (USA).sfc в папку"},
    {"\"roms\" folder beside the game.","папку «roms» рядом с игрой."},
    {"Place Super Mario All-Stars (USA).sfc","Поместите ROM Super Mario All-Stars (USA).sfc"},
    {"in the game folder or a \"roms\" folder","в папку игры или в папку «roms»"},
    {"(CRC32 925637C7, 2048 KB; zipped is fine).","(CRC32 925637C7, 2048 КБ; архив ZIP подходит)."},
    {"Tap here to choose your","Выберите здесь"},
    {"Super Mario All-Stars (USA) ROM","ROM Super Mario All-Stars (USA)"},
    {"(.sfc or .smc, 2048 KB).","(.sfc или .smc, 2048 КБ)."},
    {"its patch can't be read","не удалось прочитать патч"},
    {"needs VSync","требуется вертикальная синхронизация"},
    {"off with Black Frame Insertion","выключено при вставке чёрного кадра"},
    {"♫ Playing","♫ Воспроизводится"},
    {"<< Rewind","<< Перемотка"},
    {">> Fast Forward",">> Ускорение"},
    {"Xbox 360 Edition","Версия для Xbox 360"},
    {"←→ Choose    Enter / (B) Play    F11 Fullscreen    Esc Quit","←→ Выбрать    Enter / (B) Играть    F11 Полный экран    Esc Выход"},
    {"←→ Choose    Enter / (A) Play    F11 Fullscreen    Esc Quit","←→ Выбрать    Enter / (A) Играть    F11 Полный экран    Esc Выход"},
    {"Starting","Запуск..."},
    {"Files","Файлы"},
    {"Save States","Быстрые сохранения"},
    {"2 Players","2 игрока"},
    {"Saved progress","Прогресс сохранён"},
    {"Second Quest","Второй квест"},
    {"Mouser","Маузер"},
    {"Save a snapshot of the game to the selected slot.","Сохранить снимок игры в выбранный слот."},
    {"Restore the snapshot in the selected slot.","Загрузить снимок игры из выбранного слота."},
    {"Jump straight to any world and level of the four games.","Переход к любому миру и уровню каждой из четырёх игр."},
    {"Toggle cheats for each game. They apply immediately.","Включение и отключение читов для каждой игры. Изменения вступают в силу сразу."},
    {"Every game's achievements, and what you have earned.","Достижения каждой игры и уже полученные награды."},
    {"Browse and listen to the soundtrack of all four games.","Просмотр и прослушивание музыки всех четырёх игр."},
    {"Display, graphics, colour, audio, controls, speed and achievements.","Экран, графика, цвет, звук, управление, скорость и достижения."},
    {"Who made this port, and where to find them.","Авторы порта и информация о проекте."},
    {"Fullscreen, monitor, widescreen and scaling.","Полный экран, монитор, широкий экран и масштабирование."},
    {"Filters, CRT effects and sprite options.","Фильтры, эффекты ЭЛТ и параметры спрайтов."},
    {"Colour profiles, picture adjustments and accessibility filters.","Цветовые профили, коррекция изображения и фильтры доступности."},
    {"Volume, latency and custom soundtracks (MSU-1 music packs).","Громкость, задержка и собственные саундтреки (музыкальные наборы MSU-1)."},
    {"Keyboard and joypad bindings for both players.","Назначение клавиш и кнопок геймпадов для обоих игроков."},
    {"How these menus look: Storybook (bright and chunky), Retro (black, bricks and a pixel font), Themed Dark (dark, under the game's own heading) or Classic (the original dark panel).","Внешний вид меню: «Книжный» (светлый и объёмный), «Ретро» (чёрный фон, кирпичи и пиксельный шрифт), «Тёмный» (оформление под стиль игры) или «Классический» (исходная тёмная панель)."},
    {"Put PNG or JPG pictures in the covers folder (Open Covers Folder below): smb1, lostlevels, smb2, smb3 and allstars (the single card), and background.","Поместите изображения PNG или JPG в папку covers (кнопка «Открыть папку обложек» ниже): smb1, lostlevels, smb2, smb3, allstars (общая карточка) и background."},
    {"The cards show your own cover pictures in place of their live previews; a card without one keeps its preview. ","На карточках вместо предпросмотра игры будут показаны ваши обложки. Если обложки нет, останется предпросмотр. "},
    {"A picture from your phone for this card (turn Game Covers on to see it).","Изображение с телефона для этой карточки (включите «Обложки игр», чтобы увидеть его)."},
    {"A picture from your phone for the launcher (turn Custom Background on).","Изображение с телефона для главного меню (включите «Свой фон»)."},
    {"A covers folder is ready beside the .xex - copy your pictures there over FTP","Папка covers создана рядом с .xex — скопируйте туда изображения по FTP."},
    {"Makes the covers folder beside the .xex. After adding pictures, switch Game Covers (or Custom Background) off and on again to read them.","Создаёт папку covers рядом с .xex. После добавления изображений выключите и снова включите «Обложки игр» (или «Свой фон»), чтобы перечитать их."},
    {"Covers folder opened - pictures are read when you switch Game Covers on","Папка обложек открыта — изображения будут прочитаны после включения «Обложки игр»."},
    {"Where your covers and background go. After adding pictures, switch Game Covers (or Custom Background) off and on again to read them.","Папка для обложек и фонового изображения. После добавления изображений выключите и снова включите «Обложки игр» (или «Свой фон»), чтобы перечитать их."},
    {"Mario and Luigi play at once, Luigi on controller 2, in Super Mario Bros., The Lost Levels and Super Mario Bros. 3 (the screen follows both; a player left idle a few seconds is brought along). Each of those games' title screens also has CO-OP GAME, which sets this.","Марио и Луиджи играют одновременно (Луиджи — на геймпаде 2) в Super Mario Bros., The Lost Levels и Super Mario Bros. 3. Экран следует за обоими игроками; если один бездействует несколько секунд, его перемещает к другому. В заставке каждой из этих игр также есть пункт CO-OP GAME, который включает этот режим."},
    {"Press A, then the button to use with Back held.","Нажмите A, затем кнопку, которую нужно использовать при удержании Back."},
    {"Press A, then the controller button to use.","Нажмите A, затем кнопку геймпада, которую нужно назначить."},
    {"Save state","Быстрое сохранение"},
    {"Load state","Быстрая загрузка"},
    {"Fast forward (hold)","Ускорение (удерживать)"},
    {"Rewind (hold)","Перемотка назад (удерживать)"},
    {"Cheats, Level Select, Fast Forward and Rewind come back. Achievements count again after Reset Game.","Читы, выбор уровня, ускорение и перемотка снова станут доступны. Достижения снова будут засчитываться после перезапуска игры."},
    {"On: earn achievements; cheats, level select, fast forward and rewind are off. Off: those come back.","Вкл.: достижения засчитываются, читы, выбор уровня, ускорение и перемотка отключены. Выкл.: эти возможности снова доступны."},
    {"Achievements exported: achievements.csv and icons","Достижения экспортированы: achievements.csv и значки."},
    {"Writes achievements.csv (ID, title, description, points, trophy, hidden, progress, unlocked and when, icons) and an icons folder, earned and locked, for tools such as PlayniteAchievements' spreadsheet import.","Создаёт файл achievements.csv (ID, название, описание, очки, трофей, скрытое, прогресс, разблокировано и дата получения), а также папку icons с изображениями полученных и недоступных наград для импорта в программы вроде PlayniteAchievements."},
    {"Across the collection","За всю коллекцию"},
    {"Each one pops up as you earn it; the menu's Achievements page lists them all.","Каждое достижение появляется на экране сразу после получения; полный список доступен в меню «Достижения»."},
    {"Cheats, Level Select, Fast Forward and Rewind stay available. Turn achievements on again in Options.","Читы, выбор уровня, ускорение и перемотка остаются доступны. Включите достижения снова в настройках."},
    {"Xbox 360 port","Порт для Xbox 360"},
    {"Ported by","Портировал"},
    {"The port of the PC port to the Xbox 360.","Перенос версии для ПК на Xbox 360."},
    {"Built with","Создано с помощью"},
    {"Xbox 360 homebrew SDK","SDK для homebrew на Xbox 360"},
    {"The toolchain and system library.","Компилятор и системная библиотека."},
    {"Vulkan on Xenos","Vulkan для Xenos"},
    {"The graphics.","Графическая подсистема."},
    {"Controllers and sound.","Геймпады и звук."},
    {"Text (public domain).","Текст (общественное достояние)."},
    {"Bitstream Vera licence","Лицензия Bitstream Vera"},
    {"The menus' font. Bitstream Vera is a trademark of Bitstream, Inc.","Шрифт меню. Bitstream Vera является товарным знаком Bitstream, Inc."},
    {"Find me over at","Найти меня можно здесь"},
    {"Opens it in your web browser.","Открывает ссылку в браузере."},
    {"Borderless is recommended. Alt+Enter or F11 toggles windowed mode.","Рекомендуется режим без рамки. Alt+Enter или F11 переключает оконный режим."},
    {"Choose which display the game appears on.","Выберите экран, на котором будет отображаться игра."},
    {"Window height as a multiple of the original 224 lines.","Высота окна, кратная исходным 224 строкам изображения."},
    {"F11 toggles windowed mode.","F11 переключает оконный режим."},
    {"Widescreen shows more of each level to the left and right. Auto matches your display.","Широкий экран показывает больше уровня слева и справа. Авто подбирает соотношение под ваш экран."},
    {"Integer scaling keeps every pixel the same size (with CRT pixels, as close to 8:7 as whole screen pixels allow).","Целочисленное масштабирование сохраняет одинаковый размер пикселей (для ЭЛТ-пропорций — максимально близко к 8:7 с учётом целых пикселей экрана)."},
    {"In widescreen, move score, lives and timers out to the screen edges (SMB3's status bar stays centred).","В широком режиме счёт, жизни и таймеры перемещаются к краям экрана (строка состояния SMB3 остаётся по центру)."},
    {"Active: enemies spawn at the edge of the wide view and behave normally there. Original: identical to the 4:3 game.","Активно: враги появляются у края расширенной области и ведут себя там как обычно. Оригинал: поведение соответствует версии 4:3."},
    {"What fills the screen where the game has nothing to show (menus, 4:3).","Что отображать в пустых областях экрана (меню, режим 4:3)."},
    {"On: synchronise with the display. Off: show frames at the game's own 60 fps (best with G-SYNC / FreeSync).","Вкл.: синхронизация с экраном. Выкл.: вывод кадров с исходной частотой игры 60 кадр/с (лучше с G-SYNC / FreeSync)."},
    {"Sharper motion: a black frame between the game's frames, like a CRT. Needs a 120 Hz screen (or 180 / 240 Hz) and VSync; the picture gets darker.","Более чёткое движение: между кадрами игры вставляется чёрный кадр, как на ЭЛТ. Требуется экран 120 Гц (или 180/240 Гц) и вертикальная синхронизация; изображение станет темнее."},
    {"Smoother motion on 100 Hz and faster screens: the refreshes between the game's 60 frames show in-between pictures (scrolling and sprites part of the way). The game still runs at 60; the picture is one frame later. With VSync off (G-SYNC / FreeSync) they're shown at the screen's rate. Not with Black Frame Insertion.","Более плавное движение на экранах от 100 Гц: между 60 кадрами игры отображаются промежуточные изображения (частичное перемещение фона и спрайтов). Игра по-прежнему работает при 60 кадр/с; изображение отстаёт на один кадр. При выключенной синхронизации (G-SYNC / FreeSync) кадры выводятся с частотой экрана. Не работает вместе со вставкой чёрных кадров."},
    {"Sharp Bilinear keeps pixels crisp without uneven sizes.","Чёткая билинейная фильтрация сохраняет резкость пикселей без неравномерного масштабирования."},
    {"RetroArch slang shader presets (.slangp) from the 'shaders' folder next to the game, in place of the filter above (and the colour settings).","Пресеты шейдеров RetroArch (.slangp) из папки shaders рядом с игрой — вместо фильтра выше и настроек цвета."},
    {"Strength of the CRT and LCD effects.","Интенсивность эффектов ЭЛТ и ЖК-экрана."},
    {"Simulated curved CRT glass.","Имитация изогнутого стекла ЭЛТ."},
    {"Reduce sprite flicker by lifting the 32 sprites per line hardware limit.","Уменьшает мерцание спрайтов, снимая аппаратное ограничение в 32 спрайта на строку."},
    {"Overall colour style of the picture.","Общий цветовой стиль изображения."},
    {"Alternate outfit colours for Mario in Super Mario Bros. and The Lost Levels.","Альтернативные цвета костюма Марио в Super Mario Bros. и The Lost Levels."},
    {"Alternate outfit colours for Luigi in Super Mario Bros. and The Lost Levels (co-op, or playing as Luigi).","Альтернативные цвета костюма Луиджи в Super Mario Bros. и The Lost Levels (кооператив или игра за Луиджи)."},
    {"Negative values are cooler (bluer), positive values warmer.","Отрицательные значения делают изображение холоднее (синее), положительные — теплее."},
    {"Shifts colours so they are easier to tell apart with colour blindness.","Корректирует цвета, чтобы их было легче различать при нарушении цветового восприятия."},
    {"The games' music (and a music pack's). 0% turns the music off and keeps the sound effects.","Музыка игр (и выбранного музыкального набора). При 0% музыка отключается, звуковые эффекты остаются."},
    {"Jumps, coins, stomps and the rest. 0% turns them off and keeps the music.","Прыжки, монеты, удары и остальные эффекты. При 0% эффекты отключаются, музыка остаётся."},
    {"Starts when you next start a game. ","Включится при следующем запуске игры. "},
    {"Choose Restart With This Pack below to hear it now (or it starts with your next game). ","Чтобы включить набор сейчас, выберите ниже «Перезапустить с этим набором» (иначе он включится при следующем запуске игры). "},
    {"Starts the game again from its title with the chosen music pack (or none).","Перезапускает игру с заставки с выбранным музыкальным набором (или без него)."},
    {"The msu folder beside the .xex is ready: one folder per pack","Папка msu создана рядом с .xex: для каждого набора нужна отдельная подпапка."},
    {"Where music packs go: an msu folder beside the .xex, one folder per pack.","Папка для музыкальных наборов: каталог msu рядом с .xex, отдельная подпапка для каждого набора."},
    {"Positional layout: the bottom face button is SNES B","Расположение кнопок: нижняя лицевая кнопка соответствует SNES B."},
    {"Press Enter / A to change.","Нажмите Enter / A, чтобы изменить назначение."},
    {"Which game's levels are listed.","Выберите, уровни какой игры отображать."},
    {"Who plays the level (chosen for you on the character select).","Кто проходит уровень (персонаж выбирается на экране выбора героя)."},
    {"One player, or Mario and Luigi at once (Luigi on controller 2), as the title screen's CO-OP GAME.","Один игрок или Марио и Луиджи одновременно (Луиджи на геймпаде 2), как в режиме CO-OP GAME на заставке."},
    {"The music pack's songs (chosen in Options > Audio), or the originals. Songs the pack doesn't have play the original.","Музыка из выбранного набора (Настройки > Звук) или оригинальные композиции. Если нужного трека нет в наборе, воспроизводится оригинал."},
    {"Classic sound test","Классический тест звука"},
    {"This state was saved while achievements weren't counting: they count again after Reset Game","Это состояние сохранено при отключённых достижениях. Их подсчёт возобновится после перезапуска игры."},
    {"Progress is kept only if the game saved it.","Прогресс сохранится, только если игра успела его записать."},
    {"Opens Menu: Select brings up this menu; the game's own Select is on the left stick button or Menu > Press Select In Game.","Нажатие Select открывает это меню; функция Select самой игры назначена на нажатие левого стика или через Menu > «Нажатие Select в игре»."},
    {"While Touching: shown once you touch the screen, hidden when a controller or keyboard is used.","При касании: элементы отображаются после касания экрана и скрываются при использовании геймпада или клавиатуры."},
    {"Left Shift","Левый Shift"},
    {"Right Shift","Правый Shift"},
    {"Left Ctrl","Левый Ctrl"},
    {"Right Ctrl","Правый Ctrl"},
    {"Left Alt","Левый Alt"},
    {"Right Alt","Правый Alt"},
    {"Page Up","Страница вверх"},
    {"Page Down","Страница вниз"},
    {"L-Stick X","Левый стик X"},
    {"L-Stick Y","Левый стик Y"},
    {"R-Stick X","Правый стик X"},
    {"R-Stick Y","Правый стик Y"},
    {"Axis 5","Ось 5"},
    {"Axis 6","Ось 6"},
    {"Hat Up","Крестовина вверх"},
    {"Hat Down","Крестовина вниз"},
    {"Hat Left","Крестовина влево"},
    {"Hat Right","Крестовина вправо"},
    {"L-Stick Down","Левый стик вниз"},
    {"L-Stick Up","Левый стик вверх"},
    {"L-Stick Right","Левый стик вправо"},
    {"L-Stick Left","Левый стик влево"},
    {"R-Stick Down","Правый стик вниз"},
    {"R-Stick Up","Правый стик вверх"},
    {"R-Stick Right","Правый стик вправо"},
    {"R-Stick Left","Правый стик влево"},
    {"Axis 5 Right","Ось 5 вправо"},
    {"Axis 5 Left","Ось 5 влево"},
    {"Axis 6 Right","Ось 6 вправо"},
    {"Axis 6 Left","Ось 6 влево"},
    {"unbound","Не назначено"}
};
  return table;
}
std::string translateUi(const std::string& source) {
  const auto it = ruUi().find(source);
  if (it != ruUi().end()) return it->second;

  // Variable slot numbers and update tags are preserved while their surrounding text is translated.
  if (source.rfind("State ", 0) == 0) {
    const size_t split = source.find(' ', 6);
    if (split != std::string::npos) {
      const std::string n = source.substr(6, split - 6);
      const std::string tail = source.substr(split);
      if (tail == " saved") return "Слот " + n + " сохранён";
      if (tail == " loaded") return "Слот " + n + " загружен";
      if (tail == " is empty") return "Слот " + n + " пуст";
      if (tail == " is not compatible") return "Слот " + n + " несовместим";
      if (tail == " (is the disk full?)") return "Не удалось сохранить состояние " + n + " (диск заполнен?)";
    }
  }
  if (source.rfind("Could not save state ", 0) == 0) {
    const std::string rest = source.substr(21);
    const size_t p = rest.find(" (is the disk full?)");
    const std::string n = p == std::string::npos ? rest : rest.substr(0, p);
    return "Не удалось сохранить состояние " + n + (p == std::string::npos ? "" : " (диск заполнен?)");
  }
  if (source.rfind("Slot ", 0) == 0 && source.find(" is empty") != std::string::npos)
    return "Слот " + source.substr(5, source.find(" is empty") - 5) + " пуст";
  const std::string progressPrefix = "Its progress in ";
  const std::string lostSuffix = " will be lost.";
  if (source.rfind(progressPrefix, 0) == 0 && source.size() > progressPrefix.size() + lostSuffix.size() &&
      source.compare(source.size() - lostSuffix.size(), lostSuffix.size(), lostSuffix) == 0)
    return "Прогресс в " + source.substr(progressPrefix.size(), source.size() - progressPrefix.size() - lostSuffix.size()) +
           " будет потерян.";
  const std::string versionPrefix = "Version ";
  const std::string versionMiddle = " is available - select the badge, or Options > Get Version ";
  if (source.rfind(versionPrefix, 0) == 0) {
    const size_t p = source.find(versionMiddle);
    if (p != std::string::npos) {
      const std::string v = source.substr(8, p - 8);
      const std::string latest = source.substr(p + versionMiddle.size());
      return "Доступна версия " + v + " — выберите значок или Настройки > Загрузить версию " + latest;
    }
  }
  // Dynamic display-rate notes retain their numeric values.
  if (source.rfind("needs 120 Hz (now ", 0) == 0)
    return "требуется 120 Гц (сейчас " + source.substr(18);
  if (source.rfind("needs 100 Hz (now ", 0) == 0)
    return "требуется 100 Гц (сейчас " + source.substr(18);
  std::string adjusted = source;
  auto replaceAll = [&](const std::string& from, const std::string& to) {
    size_t pos = 0;
    while ((pos = adjusted.find(from, pos)) != std::string::npos) {
      adjusted.replace(pos, from.size(), to);
      pos += to.size();
    }
  };
  replaceAll("Xbox 360 Edition", "Версия для Xbox 360");
  replaceAll("Super Nintendo classics", "Классика Super Nintendo");
  replaceAll("1-2 Players", "1–2 игрока");
  replaceAll("1 Player", "1 игрок");
  replaceAll("Second Quest", "Второй квест");
  replaceAll("Empty", "Пусто");
  replaceAll(" download page in your browser", " — страница загрузки в браузере");
  replaceAll(" in your browser", " в браузере");
  replaceAll(" in co-op", " в кооперативе");
  replaceAll(" to run the game at 4x speed (sound off).", " для ускорения игры в 4 раза (звук выключен).");
  replaceAll(" to step back through the last minute of play. Saved game progress is never undone.",
             " для перемотки на последнюю минуту игры. Прогресс сохранений при этом не откатывается.");
  replaceAll(" in game).", " в игре).");
  replaceAll(" from your next Reset Game", " со следующего перезапуска игры");
  replaceAll(" left for the All-Stars menu: back to the launcher", " — назад в меню All-Stars: возврат в главное меню");
  replaceAll(" to earn across ", " для получения в ");
  replaceAll(" unlocked", " разблокировано");
  replaceAll(" Joypad", " — геймпад");
  replaceAll(" Keyboard", " — клавиатура");
  replaceAll(" Play", " Играть");
  replaceAll(" Erase", " Удалить");
  replaceAll(" Load", " Загрузить");
  replaceAll(" Back", " Назад");

  replaceAll(" Hz, timed to each refresh", " Гц, синхронизация с каждым обновлением");
  replaceAll(" Hz, ", " Гц, ");
  replaceAll(" in-between", " промежуточных кадров");
  if (adjusted.size() > 3 && adjusted.compare(adjusted.size() - 3, 3, " Hz") == 0)
    adjusted.replace(adjusted.size() - 3, 3, " Гц");
  const std::string& value = adjusted;
  const std::string availableSuffix = " available";
  if (value.size() > availableSuffix.size() && value[0] == 'v' &&
      value.compare(value.size() - availableSuffix.size(), availableSuffix.size(), availableSuffix) == 0)
    return "Доступна версия " + value.substr(1, value.size() - 1 - availableSuffix.size());
  static const std::pair<const char*, const char*> prefixes[] = {
    {"Choose Cover: ", "Выбрать обложку: "}, {"Get Version ", "Загрузить версию "},
    {"Version ", "Версия "}, {"Update available: v", "Доступно обновление: v"},
    {"Slot ", "Слот "}, {"State ", "Слот "}, {"File ", "Файл "}, {"Track ", "Трек "},
    {"Player ", "Игрок "}, {"World ", "Мир "}, {"Pad ", "Геймпад "},
    {"Progress ", "Прогресс "}, {"Exported to ", "Экспортировано в "},
    {"Achievements exported to ", "Достижения экспортированы в "}, {"Secret: ", "Секрет: "},
    {"Button ", "Кнопка "}, {"Key ", "Клавиша "}, {"Axis ", "Ось "}, {"Hat ", "Крестовина "},
    {"Menu button", "Кнопка Menu"}, {"Joypad", "Геймпад"}, {"Keyboard", "Клавиатура"},
    {"Saves the game picture (without the menu) to the screenshots folder (", "Сохраняет снимок игры (без меню) в папку скриншотов ("},
    {"Press a button for ", "Нажмите кнопку для "},
    {"Opened the version ", "Открыта страница версии "}, {"Opened ", "Открыта страница "},
    {"Not used: ", "Не используется: "}, {"Playing ", "Воспроизводится "},
    {"Erase File ", "Удалить файл "}, {"Hold ", "Удерживайте "}, {"Start ", "Запустить "}
  };
  for (const auto& p : prefixes) {
    const std::string prefix(p.first);
    if (value.compare(0, prefix.size(), prefix) == 0)
      return std::string(p.second) + value.substr(prefix.size());
  }
  return value;
}
}  // namespace

std::string translateUiUtf8(const std::string& s) { return translateUi(s); }

static std::wstring decodeUtf8(const std::string& s) {
  std::wstring w;
  w.reserve(s.size());
  for (size_t i = 0; i < s.size();) {
    uint8_t c = (uint8_t)s[i];
    uint32_t cp;
    int n;
    if (c < 0x80) cp = c, n = 1;
    else if ((c & 0xe0) == 0xc0) cp = c & 0x1f, n = 2;
    else if ((c & 0xf0) == 0xe0) cp = c & 0x0f, n = 3;
    else if ((c & 0xf8) == 0xf0) cp = c & 0x07, n = 4;
    else cp = 0xfffd, n = 1;
    if (i + n > s.size()) {
      cp = 0xfffd;
      n = (int)(s.size() - i);
    } else {
      for (int k = 1; k < n; k++) cp = cp << 6 | ((uint8_t)s[i + k] & 0x3f);
    }
    i += n;
    if (sizeof(wchar_t) == 2 && cp >= 0x10000) {
      cp -= 0x10000;
      w += (wchar_t)(0xd800 + (cp >> 10));
      w += (wchar_t)(0xdc00 + (cp & 0x3ff));
    } else {
      w += (wchar_t)cp;
    }
  }
  return w;
}

std::wstring widenUtf8(const std::string& s) { return decodeUtf8(s); }

std::wstring widenUiUtf8(const std::string& s) { return decodeUtf8(translateUi(s)); }

std::string narrowUtf8(const std::wstring& w) {
  std::string s;
  s.reserve(w.size());
  for (size_t i = 0; i < w.size(); i++) {
    uint32_t cp = (uint32_t)w[i];
    if (sizeof(wchar_t) == 2 && cp >= 0xd800 && cp < 0xdc00 && i + 1 < w.size()) {
      uint32_t lo = (uint32_t)w[i + 1];
      if (lo >= 0xdc00 && lo < 0xe000) {
        cp = 0x10000 + ((cp - 0xd800) << 10) + (lo - 0xdc00);
        i++;
      }
    }
    if (cp < 0x80) {
      s += (char)cp;
    } else if (cp < 0x800) {
      s += (char)(0xc0 | cp >> 6);
      s += (char)(0x80 | (cp & 0x3f));
    } else if (cp < 0x10000) {
      s += (char)(0xe0 | cp >> 12);
      s += (char)(0x80 | ((cp >> 6) & 0x3f));
      s += (char)(0x80 | (cp & 0x3f));
    } else {
      s += (char)(0xf0 | cp >> 18);
      s += (char)(0x80 | ((cp >> 12) & 0x3f));
      s += (char)(0x80 | ((cp >> 6) & 0x3f));
      s += (char)(0x80 | (cp & 0x3f));
    }
  }
  return s;
}
