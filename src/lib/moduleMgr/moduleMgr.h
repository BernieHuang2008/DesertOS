#ifndef MODULE_MANAGER_H
#define MODULE_MANAGER_H

namespace DesertOS
{
    /* Events */
    enum Event
    {
        MAIN_LOOP,
        ON_MORSE_INPUT,
        EPDISPLAY_REFRESH,
        ON_BACK_CMD,

        __length
    };
    void triggerEvent(Event eventType, void* data);
    void triggerEvent(Event eventType, int data);
    void triggerEvent(Event eventType);


    /* Listener */
    struct EventListener
    {
        Event eventType;
        void (*callback)(void* data);

        EventListener *prev;
        EventListener *next;
    };
    void chainlist_add_after(EventListener *thisNode, EventListener *newNode);
    // void chainlist_add_before(EventListener *thisNode, EventListener *newNode);
    void chainlist_remove(EventListener *thisNode);

    void addListener(EventListener *listener);
    void removeListener(EventListener *listener);

    /* Listener List */
    extern EventListener listenerListHead[Event::__length];

    /* Module */
    struct Module
    {
        const char *name;
        void (*init)();
        void (*deinit)();
        struct EventListener *listeners;
        int listenerCount;
    };

    void loadModule(Module *module);
    void unloadModule(Module *module);

    extern Module *currApp;
};

#endif