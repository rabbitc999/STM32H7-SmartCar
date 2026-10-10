#ifndef GUI_RUNTIME_H
#define GUI_RUNTIME_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C"
{
#endif
/* Cooperative GUI task only; never allocate from an interrupt. */
typedef int (*GUI_BandWriter)(uint16_t y, uint16_t width, uint16_t rows, const uint8_t *pixels);
void GUI_RuntimeInit(void *arena, size_t bytes, void *shadow, size_t shadowBytes);
void *GUI_RuntimeAllocate(size_t bytes);
void GUI_RuntimeFree(void *pointer);
uint32_t GUI_RuntimeCapacity(void);
uint32_t GUI_RuntimeUsed(void);
int GUI_RuntimePresent(const void *frame, uint16_t width, uint16_t height);
int GUI_RuntimeService(GUI_BandWriter writer);
int GUI_RuntimeCopyFrame(void *destination, size_t capacity, uint16_t *width, uint16_t *height);
extern volatile uint32_t g_GUIAllocationFailures, g_GUIInvalidFrees;
extern volatile uint32_t g_GUITransferBytes, g_GUIDirtyBands, g_GUISkippedBands, g_GUITransferErrors;
#ifdef __cplusplus
}
#endif
#endif
