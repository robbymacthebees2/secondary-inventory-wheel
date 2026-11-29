constexpr u8 kOcarinaSongGuideLetterIndex = 16;
constexpr u16 kOcarinaSongGuideSubjectId = 0xFFF0;
constexpr u16 kOcarinaSongGuideNameId = 0xFFF1;
constexpr u16 kOcarinaSongGuideTextId = 0xFFF2;
constexpr std::array<const char*, 12> kOcarinaSongGuideLines = {
    "Song of Healing: L R D L R D",
    "Minuet of Forest: A U L R L R",
    "Epona's Song: U L R U L R",
    "Saria's Song: D R L D R L",
    "Song of Soaring: D L U D L U",
    "Elegy of Emptiness: R L R D R U L",
    "Goron Lullaby: A R L A R L R A",
    "Sonata of Awakening: U L U L A R A",
    "Song of Storms: D R U D R U",
    "Oath to Order: R D A D R U",
    "Zelda's Lullaby: L U R L U R",
    "New Wave Bossa Nova: L U L R D L R",
};
bool g_ocarinaSongGuideLetterOpen = false;
bool g_ocarinaSongGuideLetterDataInstalled = false;
bool g_ocarinaSongGuideTemporaryNumberInstalled = false;
bool g_ocarinaSongGuideLetterHiddenFromMail = false;
dMenu_LetterData g_ocarinaSongGuidePreviousLetterData{};
u8 g_ocarinaSongGuideTemporaryNumberIndex = 0;
u8 g_ocarinaSongGuidePreviousNumber = 0;
u16 g_ocarinaSongGuideVisibleNameId = 0;

DEFINE_HOOK(&dMenu_Letter_c::getLetterNum, OcarinaLetterCount);
DEFINE_HOOK(&dMenu_Letter_c::letter_init_calc, OcarinaLetterInitCalc);
DEFINE_HOOK(&dMeter2Info_getNewLetterNum, OcarinaLetterNewCount);
DEFINE_HOOK(&dMeter2Info_setNewLetterSender, OcarinaLetterNewSender);
DEFINE_HOOK(&dMeter2Info_recieveLetter, OcarinaLetterReceive);
DEFINE_HOOK(&dMsgStringBase_c::getStringLocal, OcarinaLetterGetString);
DEFINE_HOOK(&dMsgStringBase_c::getStringPageLocal, OcarinaLetterGetStringPage);
DEFINE_HOOK(&dMsgStringBase_c::getPageMax, OcarinaLetterGetPageMax);
DEFINE_HOOK(&dMenu_Letter_c::read_open_init, OcarinaLetterReadOpen);
DEFINE_HOOK(&dMenu_Letter_c::read_close_init, OcarinaLetterReadClose);

void prepare_ocarina_song_guide_letter_data() {
    if (!g_ocarinaSongGuideLetterDataInstalled) {
        g_ocarinaSongGuidePreviousLetterData =
            dMenu_Letter::letter_data[kOcarinaSongGuideLetterIndex];
        g_ocarinaSongGuideLetterDataInstalled = true;
    }
    dMenu_Letter::letter_data[kOcarinaSongGuideLetterIndex] = {
        kOcarinaSongGuideSubjectId,
        kOcarinaSongGuideNameId,
        kOcarinaSongGuideTextId,
        0,
    };
}

HookAction prepare_ocarina_song_guide_letter(ModContext*, void*, void*, void*) {
    prepare_ocarina_song_guide_letter_data();
    return HOOK_CONTINUE;
}

void include_ocarina_song_guide_in_letter_list(ModContext*, void*, void* retval, void*) {
    if (retval == nullptr) {
        return;
    }

    if (g_ocarinaSongGuideTemporaryNumberInstalled) {
        dComIfGs_setGetNumber(
            g_ocarinaSongGuideTemporaryNumberIndex, g_ocarinaSongGuidePreviousNumber);
        g_ocarinaSongGuideTemporaryNumberInstalled = false;
    }

    const u8 letterCount = *static_cast<u8*>(retval);
    if (letterCount >= 64) {
        return;
    }
    for (u8 index = 0; index < letterCount; ++index) {
        if (dComIfGs_getGetNumber(index) == kOcarinaSongGuideLetterIndex + 1) {
            return;
        }
    }

    g_ocarinaSongGuideTemporaryNumberIndex = letterCount;
    g_ocarinaSongGuidePreviousNumber = dComIfGs_getGetNumber(letterCount);
    dComIfGs_setGetNumber(letterCount, kOcarinaSongGuideLetterIndex + 1);
    g_ocarinaSongGuideTemporaryNumberInstalled = true;
    *static_cast<u8*>(retval) = letterCount + 1;
}

void restore_ocarina_song_guide_temporary_number() {
    if (g_ocarinaSongGuideTemporaryNumberInstalled) {
        dComIfGs_setGetNumber(
            g_ocarinaSongGuideTemporaryNumberIndex, g_ocarinaSongGuidePreviousNumber);
        g_ocarinaSongGuideTemporaryNumberInstalled = false;
    }
}

void hide_ocarina_song_guide_from_new_mail() {
    if (!g_ocarinaSongGuideLetterDataInstalled || g_ocarinaSongGuideLetterHiddenFromMail) {
        return;
    }
    g_ocarinaSongGuideVisibleNameId =
        dMenu_Letter::letter_data[kOcarinaSongGuideLetterIndex].mName;
    dMenu_Letter::letter_data[kOcarinaSongGuideLetterIndex].mName = 0;
    g_ocarinaSongGuideLetterHiddenFromMail = true;
}

void restore_ocarina_song_guide_after_new_mail() {
    if (!g_ocarinaSongGuideLetterHiddenFromMail) {
        return;
    }
    dMenu_Letter::letter_data[kOcarinaSongGuideLetterIndex].mName =
        g_ocarinaSongGuideVisibleNameId;
    g_ocarinaSongGuideLetterHiddenFromMail = false;
}

void restore_ocarina_song_guide_letter_data() {
    restore_ocarina_song_guide_temporary_number();
    restore_ocarina_song_guide_after_new_mail();
    if (g_ocarinaSongGuideLetterDataInstalled) {
        dMenu_Letter::letter_data[kOcarinaSongGuideLetterIndex] =
            g_ocarinaSongGuidePreviousLetterData;
        g_ocarinaSongGuideLetterDataInstalled = false;
    }
    g_ocarinaSongGuideLetterOpen = false;
}

void restore_ocarina_song_guide_letter_number(ModContext*, void*, void*, void*) {
    restore_ocarina_song_guide_temporary_number();
}

HookAction hide_ocarina_song_guide_from_new_mail_check(ModContext*, void*, void*, void*) {
    hide_ocarina_song_guide_from_new_mail();
    return HOOK_CONTINUE;
}

void restore_ocarina_song_guide_after_new_mail_check(ModContext*, void*, void*, void*) {
    restore_ocarina_song_guide_after_new_mail();
}

HookAction set_ocarina_song_guide_label(ModContext*, void* args, void* retval, void*) {
    if (args == nullptr) {
        return HOOK_CONTINUE;
    }

    const u32 messageId = mods::arg<u32>(args, 1);
    const char* text = nullptr;
    if (messageId == kOcarinaSongGuideSubjectId) {
        text = "Ocarina Song Guide";
    } else if (messageId == kOcarinaSongGuideNameId) {
        text = "Link";
    } else {
        return HOOK_CONTINUE;
    }

    if (auto* textBox = mods::arg<J2DTextBox*>(args, 2)) {
        textBox->setString(text);
    }
    if (auto* rubyTextBox = mods::arg<J2DTextBox*>(args, 3)) {
        rubyTextBox->setString("");
    }
    if (retval != nullptr) {
        *static_cast<f32*>(retval) = 0.0f;
    }
    return HOOK_SKIP_ORIGINAL;
}

HookAction set_ocarina_song_guide_page(ModContext*, void* args, void* retval, void*) {
    if (args == nullptr || mods::arg<u32>(args, 1) != kOcarinaSongGuideTextId) {
        return HOOK_CONTINUE;
    }

    const size_t page = mods::arg<u8>(args, 2);
    const size_t linesPerPage = mods::arg<u8>(args, 3);
    const size_t firstLine = page * linesPerPage;
    char pageText[512]{};
    size_t length = 0;
    for (size_t line = firstLine;
         line < kOcarinaSongGuideLines.size() &&
         line < firstLine + linesPerPage && length < sizeof(pageText) - 1;
         ++line)
    {
        if (length != 0) {
            pageText[length++] = '\n';
        }
        const size_t lineLength = std::strlen(kOcarinaSongGuideLines[line]);
        if (lineLength > sizeof(pageText) - length - 1) {
            break;
        }
        std::memcpy(pageText + length, kOcarinaSongGuideLines[line], lineLength);
        length += lineLength;
    }
    pageText[length] = '\0';

    if (auto* textBox = mods::arg<J2DTextBox*>(args, 4)) {
        textBox->setString(pageText);
    }
    if (auto* rubyTextBox = mods::arg<J2DTextBox*>(args, 5)) {
        rubyTextBox->setString("");
    }
    if (retval != nullptr) {
        *static_cast<f32*>(retval) = 0.0f;
    }
    return HOOK_SKIP_ORIGINAL;
}

HookAction set_ocarina_song_guide_page_count(ModContext*, void* args, void* retval, void*) {
    if (!g_ocarinaSongGuideLetterOpen || args == nullptr || retval == nullptr) {
        return HOOK_CONTINUE;
    }

    const int linesPerPage = mods::arg<int>(args, 1);
    const u8 pageCount =
        linesPerPage > 0
            ? static_cast<u8>(
                  (kOcarinaSongGuideLines.size() + static_cast<size_t>(linesPerPage) - 1) /
                  static_cast<size_t>(linesPerPage))
            : 1;
    *static_cast<u8*>(retval) = pageCount;
    return HOOK_SKIP_ORIGINAL;
}

HookAction begin_ocarina_song_guide_letter(ModContext*, void* args, void*, void*) {
    auto* menu = mods::arg<dMenu_Letter_c*>(args, 0);
    if (menu == nullptr) {
        g_ocarinaSongGuideLetterOpen = false;
        return HOOK_CONTINUE;
    }

    const size_t selection = static_cast<size_t>(menu->field_0x36f) * 6 + menu->mIndex;
    g_ocarinaSongGuideLetterOpen =
        selection < 54 &&
        menu->field_0x3ac[selection] == kOcarinaSongGuideLetterIndex + 1;
    return HOOK_CONTINUE;
}

HookAction end_ocarina_song_guide_letter(ModContext*, void*, void*, void*) {
    g_ocarinaSongGuideLetterOpen = false;
    return HOOK_CONTINUE;
}
