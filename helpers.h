#ifndef HELPERS_H
#define HELPERS_H
#include "plane_packet.h"
#include <qobject.h>
#include <qwidget.h>

template <typename TIn, typename TOut>
static TOut* FindParentInTree(TIn* child)
{
    if(!std::is_base_of<QObject, TIn>() || !std::is_base_of<QObject, TOut>())
    {
        return nullptr;
    }
    QWidget* ptr = child;
    while(ptr)
    {
        QObject* temp = ptr->parent();
        if(!temp)
        {
            return nullptr;
        }
        TOut* cast_temp = dynamic_cast<TOut*>(temp);
        if(cast_temp != nullptr)
        {
            return cast_temp;
        }
        ptr = dynamic_cast<QWidget*>(temp);
    }
    return nullptr;
}
extern bool last_packet;
bool get_packet(plane_packet* ptr);

#endif // HELPERS_H
