#ifndef FERFAR
#define FERFAR

#include <Texject.h>
#include <string>
#include <mutex>

using namespace std;

int ferryfair (Txj_& ffHttp);
void initFerryFair (Txj_& cfg);
void uninitFerryFair ();
void saveFerryFair (void* pcfg);
extern mutex mtxSaveUsers;
extern mutex mtxSaveRbs;
extern atomic<bool> saveUsers;
extern atomic<bool> saveRbs;
extern atomic<bool> saveNameints;
extern atomic<bool> saveFerryfair;
#endif
