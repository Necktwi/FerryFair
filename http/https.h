#ifndef HTTPS
#define HTTPS

#include <functional>
#include <filesystem>
#include <queue>
#include <thread>
#include <shared_mutex>
#include <condition_variable>
#include <map>
#include <Texject.h>
#include <FerryTimeStamp.h>

#define Txj_ Txj_
#define let auto;

namespace fs= std::filesystem;

extern Txj_ cfg;
enum HTTPLOG {
	HL = 1<<11,
	FL = 1<<12,
	SM = 1<<15,
	FLL = 1<<16,
	HSL = 1<<17,
	HLL = 1<<18,
	HLLL = 1<<19
};

extern ccp jsonMime;
extern ccp txtMime;
extern ccp htmlMime;
extern ccp okStr;
extern atomic<bool> atmcRunning;

struct MkHttpArgs {
	ccp body;
	ccp ctype;
	int bsz;
	int code;
	ccp codeMsg;
	ccp addlHdrs;
	bool cchCtrl;
	ccp insCntnt;
	int insAt;
	MkHttpArgs (
		ccp body, ccp ctype = txtMime, int bsz=-1,
		const int code = 200, ccp codeMsg = okStr, ccp addlHdrs = nullptr) :
		body(body), ctype(ctype), bsz(bsz), code(code),
		codeMsg(codeMsg), addlHdrs(addlHdrs) {};
	MkHttpArgs ():
		body(nullptr), ctype(txtMime), bsz(-1), code(200), codeMsg(okStr),
		addlHdrs(nullptr), cchCtrl(false), insCntnt(nullptr), insAt(0){};
	void init () {
		body= nullptr;
		ctype= htmlMime;
		bsz= -1;
		int code= 200;
		codeMsg= okStr;
		addlHdrs= nullptr;
		cchCtrl= false;
	}
};

char* fileToStr (fs::path& fspath, char* buf= nullptr);
int mkHttpRes (string& res, MkHttpArgs& args);
int mkHttpRes (
	Txj_& ffHttp, ccp body= nullptr, ccp ctype= "text/plain", int bsz= -1,
	const int code= 200, ccp codeMsg= "OK", ccp addlHdrs= nullptr);
int mkHttpRes (Txj_& ffHttp, Txj_& body);
inline int mkHttpRes (
	Txj_& ffHttp, string body, ccp ctype = "text/plain",
	const int code = 200, ccp codeMsg = "OK", ccp addlHdrs = "") {
	return mkHttpRes(
		ffHttp, body.c_str(), ctype, body.length(), code, codeMsg, addlHdrs);
}
class HTML_;
int mkHttpRes (
	Txj_& ffHttp, HTML_& html, ccp ctype= htmlMime,
	const int code= 200, ccp codeMsg= "OK", ccp addlHdrs= nullptr);
extern set<Txj_*> pFSetToSave;
extern mutex setSavMtx;
extern atomic<bool> saveTxjStop;
constexpr uint32_t fnv1a (const char *s, uint32_t hash = 2166136261u) {
	return (*s == 0) ? hash : fnv1a(s + 1, (hash ^ uint32_t(*s)) * 16777619u);
}
constexpr uint32_t operator ""_hash (const char *s, size_t) {
	return fnv1a(s);
}
extern map<Txj_*, shared_mutex> ffFileMtx;
#endif
