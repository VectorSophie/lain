#ifndef HEAP_H
#define HEAP_H

void *AllocHeapBlock(int size);
void FreeHeapBlock(void *address);
int InitHeapArea(void *base, int size);
int GetLeftMemory(void);

#endif
