#include "main.h"
#include "ui.h"
#include <SD.h>
#include "src/lib/libds1302/libds1302.h"
#include "src/lib/libmorse/libmorse.h"
#include "src/lib/moduleMgr/moduleMgr.h"
#include "src/debug.h"
#include "src/settings.h"

namespace M_APP_NOTE
{
    enum PAGE
    {
        HOME,
        QUICK_NOTE,
    };

    PAGE currPage;
    string note_content;
    string origin_content;
    string currPath;

    void morse_callback(void *data)
    {
        if (data == nullptr)
            return;
        MorseProcessedResult *result = static_cast<MorseProcessedResult *>(data);

        if (!result->decodedMessage.starts_with("/")) // not a command
        {
            Debug("[AppNote] Received Morse input: %s\n", result->decodedMessage.c_str());

            if (currPage == PAGE::QUICK_NOTE)
            {
                note_content += result->decodedMessage + " ";
                origin_content += result->originSignal + "/";
                draw_qn_ui();
                return;
            }

        }
    }

    void back_to_home(void *data)
    {
        if (currPage == PAGE::QUICK_NOTE)
        {
            DesertOS::unloadModule(&module);
            return;
        }
        Debug("[AppNote] Going back to HOME page from BACK command\n");
        currPage = PAGE::HOME;
        draw_main_ui();
    }

    void start_quick_note()
    {
        Debug("[AppNote] Starting Quick Note...\n");
        currPage = PAGE::QUICK_NOTE;
        note_content.clear();
        origin_content.clear();
        draw_qn_ui();
    }

    void start_home()
    {
        Debug("[AppNote] Starting Home page...\n");
        currPage = PAGE::HOME;
        note_content.clear();
        origin_content.clear();
        draw_main_ui();
    }
}

namespace M_APP_NOTE
{
    DesertOS::EventListener listeners[] = {
        {DesertOS::Event::ON_MORSE_INPUT, morse_callback, nullptr, nullptr},
        {DesertOS::Event::ON_BACK_CMD, back_to_home, nullptr, nullptr}
    };

    void init()
    {
        note_content = "";
        origin_content = "";
        currPath = "/Note";
        // dir_pg = 0;
    }

    void deinit()
    {
        if (currPage == PAGE::QUICK_NOTE)
        {
            if (note_content.empty())
            {
                Debug("[AppNote] Quick Note is empty, not saving.\n");
                return;
            }
            time_t now = ds1302_read_time();
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%Y-%m-%d_%H-%M-%S", localtime(&now));
            string filename = "/Note/QuickNote/" + string(timeStr) + ".txt";
            Debug("[AppNote] Saving note content: To file: '%s'\n", filename.c_str());

            SD.begin();
            SD.mkdir("/Note/QuickNote");
            auto file = SD.open(filename.c_str(), FILE_WRITE);
            if (!file)
            {
                Debug("[AppNote] Failed to open file for writing: '%s'\n", filename.c_str());
                return;
            }
            file.write((const uint8_t *)note_content.c_str(), note_content.length());
            file.flush();
            file.close();
            Debug("[AppNote] Note saved successfully.\n");
            return;
        }
    }

    DesertOS::Module module = {
        "APP_NOTE",
        init,
        deinit,
        listeners,
        2};
}