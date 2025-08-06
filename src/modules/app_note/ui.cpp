#include "ui.h"
#include "main.h"

#include "src/lib/libepd/EPD_3in52.h"
#include "src/lib/libcanvas/libcanvas.h"
#include "src/lib/moduleMgr/moduleMgr.h"
#include "src/debug.h"
#include "src/settings.h"
#include <SD.h>
#include <FS.h>

#include <string>

void M_APP_NOTE::draw_main_ui()
{
    // FS::File curr_dir;
    // FS::File last_entry;
    // int dir_fcnt = -1;
    // int dir_pg = 0;
    // Debug("[AppNote] Drawing main UI...\n");

    // libcanvas::Canvas canvas;
    // canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
    // auto ctx = canvas.getContext2D();
    // canvas.add_info_bar(L"笔记");

    // // list dir
    // curr_dir = SD.open("/Note");
    // if (!curr_dir)
    // {
    //     Debug("[AppNote] Failed to open /Note directory.\n");
    //     return;
    // }

    // if (dir_fcnt < 0)
    // {
    //     while (curr_dir.getNextFileName())
    //     {
    //         dir_fcnt++;
    //     }
    //     curr_dir.rewindDirectory();
    //     last_entry = curr_dir;
    // }

    // // options
    // ctx->font = "font12";
    // for (int i = 0; i < 15; i++)
    // {
    //     auto entry = last_entry.openNextFile();
    //     if (i+15*dir_pg >= dir_fcnt)
    //     {
    //         break; // No more entries to display
    //     }

    //     if (entry.isDirectory())
    //     {
    //         ctx->fillStyle = libcanvas::Color::WHITE;
    //         ctx->fillText(string("[DIR] ") + entry.name(), 0, 30 + i * 12);
    //     }
    //     else if (entry.isFile())
    //     {
    //         ctx->fillStyle = libcanvas::Color::BLACK;
    //         ctx->fillText(string(entry.name()), 0, 30 + i * 12);
    //     }
    //     last_entry = entry;
    // }

    // // bottom bar
    // ctx->fillStyle = libcanvas::Color::BLACK;
    // ctx->fillRect(0, 344, EPD_3IN52_WIDTH, 16);
    // ctx->fillStyle = libcanvas::Color::WHITE;
    // ctx->fillText(itoa(dir_pg * 15) + string("/") + itoa(dir_fcnt), 10, 346);

    // // upload
    // canvas.upload();
    // DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 2);
}

void M_APP_NOTE::draw_qn_ui()
{
    Debug("[AppNote] Drawing Quick Note UI...\n");

    libcanvas::Canvas canvas;
    canvas.initialize(EPD_3IN52_WIDTH, EPD_3IN52_HEIGHT);
    auto ctx = canvas.getContext2D();

    // title
    canvas.add_info_bar(L"快速笔记");

    // note content
    ctx->fillStyle = libcanvas::Color::BLACK;
    ctx->font = "font12";
    for (int i = 0; i < note_content.length(); i += 31)
    {
        string line = note_content.substr(i, 31);
        if (find(line.begin(), line.end(), '\n') != line.end())
        {
            line = line.substr(0, i - 1); // Limit to 31 characters per line
            i = line.find('\n') + 1 - 31; // Skip to next line if newline is found
            // i/31 will round down, so it will not affect the current line
        }
        ctx->fillText(line, 0, 30 + (i / 31) * 12);
    }

    // upload
    canvas.upload();
    DesertOS::triggerEvent(DesertOS::Event::EPDISPLAY_REFRESH, 2);
}