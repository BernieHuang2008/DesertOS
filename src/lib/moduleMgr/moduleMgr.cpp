#include "moduleMgr.h"
#include "src/debug.h"

using namespace DesertOS;

/* Listener Array */
EventListener DesertOS::listenerListHead[Event::__length] = {Event::__length, nullptr, nullptr, nullptr};

/* Listener Operation*/
void DesertOS::addListener(EventListener *listener)
{
    // no validation for eventType
    EventListener *head = &listenerListHead[listener->eventType];

    chainlist_add_after(head, listener);
}

void DesertOS::removeListener(EventListener *listener)
{
    chainlist_remove(listener);
}

/* Module Load/Unload */
void DesertOS::loadModule(Module *module)
{
    // Initialize the module
    if (module->init != nullptr)
    {
        module->init();
    }
    // Add listeners to the global listener list
    for (int i = 0; i < module->listenerCount; i++)
    {
        addListener(&module->listeners[i]);
    }
}

void DesertOS::unloadModule(Module *module)
{
    if (module == nullptr)
    {
        Debug("[ModuleMgr] Unload failed: Module is null.\n");
        return;
    }

    // DeInitialize the module
    module->deinit();

    // Remove listeners from the global listener list
    for (int i = 0; i < module->listenerCount; i++)
    {
        chainlist_remove(&module->listeners[i]);
    }
}

/* Trigger Event */
void DesertOS::triggerEvent(Event eventType, void *data)
{
    EventListener *listener = &listenerListHead[eventType];
    while (listener != nullptr)
    {
        if (listener->callback != nullptr)
        {
            // Call callback with the provided data
            listener->callback(data);
        }
        listener = listener->next; // Move to the next listener
    }
}
void DesertOS::triggerEvent(Event eventType, int data)
{
    triggerEvent(eventType, &data);
}
void DesertOS::triggerEvent(Event eventType)
{
    triggerEvent(eventType, nullptr);
}

/* Chain List */
void DesertOS::chainlist_add_after(EventListener *thisNode, EventListener *newNode)
{
    newNode->next = thisNode->next;
    newNode->prev = thisNode;
    if (thisNode->next != nullptr)
    {
        thisNode->next->prev = newNode;
    }
    thisNode->next = newNode;
}

// void DesertOS::chainlist_add_before(EventListener *thisNode, EventListener *newNode)
// {
//     newNode->prev = thisNode->prev;
//     newNode->next = thisNode;
//     if (thisNode->prev != nullptr)
//     {
//         thisNode->prev->next = newNode;
//     }
//     thisNode->prev = newNode;
// }

void DesertOS::chainlist_remove(EventListener *thisNode)
{
    if (thisNode->prev != nullptr)
    {
        thisNode->prev->next = thisNode->next;
    }
    if (thisNode->next != nullptr)
    {
        thisNode->next->prev = thisNode->prev;
    }
    thisNode->prev = nullptr;
    thisNode->next = nullptr;
}


Module *DesertOS::currApp = nullptr; // Current application module
