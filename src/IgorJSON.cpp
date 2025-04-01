/*	IgorJSON.c -- illustrates Igor external functions.
    
    HR, 091021
        Updated for 64-bit compatibility.

    HR, 2013-02-08
        Updated for Xcode 4 compatibility. Changed to use XOPMain instead of main.
        As a result the XOP now requires Igor Pro 6.20 or later.
*/

#include "XOPStandardHeaders.h"			// Include ANSI headers, Mac headers, IgorXOP.h, XOP.h and XOPSupport.h
#include "IgorJSON.h"
#include "IgorUtils.h"
#include "Implementation.h"
#include "Base64.h"

class Finally {
public:
    Finally(std::function<void()> f) :
        _f(f)
    {}
    ~Finally() {_f();}

private:
    std::function<void()> _f;
};

int HandleExceptions(std::function<void()> func) {
    try {
        func();
    }
    catch (int e) {
        return e;
    }
    catch (std::bad_alloc) {
        return NOMEM;
    }
    catch (std::exception& e) {
        XOPNotice(e.what());
        XOPNotice("\r");
        return GENERAL_BAD_VIBS;
    }
    catch (...) {
        return GENERAL_BAD_VIBS;
    }
    return 0;
}

/* Global Variables (none) */

#pragma pack(2)		// All structures passed to Igor are two-byte aligned.
struct IJSONIsValidObjectParams
{
    Handle contentsH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    double result;
};
typedef struct IJSONIsValidObjectParams IJSONIsValidObjectParams;

struct IJSONNewObjectParams {
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONNewObjectParams IJSONNewObjectParams;

struct IJSONInsertStringParams {
    Handle contentsH;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertStringParams IJSONInsertStringParams;

struct IJSONInsertStringArrayParams
{
    waveHndl strWave;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertStringArrayParams IJSONInsertStringArrayParams;

struct IJSONInsertNumberParams
{
    double val;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertNumberParams IJSONInsertNumberParams;

struct IJSONInsertNumberArrayParams
{
    waveHndl valsWave;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertNumberArrayParams IJSONInsertNumberArrayParams;

struct IJSONInsertBooleanParams
{
    double val;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertBooleanParams IJSONInsertBooleanParams;

struct IJSONInsertBooleanArrayParams
{
    waveHndl valsWave;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertBooleanArrayParams IJSONInsertBooleanArrayParams;

struct IJSONInsertObjectParams
{
    Handle contentsH;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertObjectParams IJSONInsertObjectParams;

struct IJSONInsertObjectArrayParams
{
    waveHndl strWave;
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertObjectArrayParams IJSONInsertObjectArrayParams;

struct IJSONInsertNullParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONInsertNullParams IJSONInsertNullParams;

#pragma pack()		// Reset structure alignment to default.

extern "C"
int IJSONIsValidObject(IJSONIsValidObjectParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->contentsH);
    });

    return HandleExceptions([=] () {
        try {
            std::string str = HandleAsString(p->contentsH);
            if (str.empty()) {
                p->result = 0;
                return;
            }
            json obj = json::parse(str);
            p->result = obj.is_object();
        }
        catch (std::invalid_argument) {
            p->result = 0;
        }
    });
}

extern "C"
int IJSONNewObject(IJSONNewObjectParams* p) {
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        p->resultH = StringAsHandle("{}");
    });
}

extern "C" 
int IJSONInsertString(IJSONInsertStringParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->contentsH);
        WMDisposeHandle(p->keyH);
        WMDisposeHandle(p->objectH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=]() {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::string value = HandleAsString(p->contentsH);

        std::string result = InsertValue(obj, key, value);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertStringArray(IJSONInsertStringArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::vector<std::string> strings = WaveToStringArray(p->strWave);

        std::string result = InsertValue(obj, key, strings);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertNumber(IJSONInsertNumberParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        double value = p->val;

        std::string result = InsertValue(obj, key, value);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertNumberArray(IJSONInsertNumberArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::vector<double> vals = WaveToDoubleArray(p->valsWave);

        std::string result = InsertValue(obj, key, vals);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertBoolean(IJSONInsertBooleanParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        double value = p->val;

        std::string result = InsertValue(obj, key, (value != 0.0));
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertBooleanArray(IJSONInsertBooleanArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::vector<double> vals = WaveToDoubleArray(p->valsWave);
        std::vector<bool> bools(vals.size());
        std::transform(vals.cbegin(), vals.cend(), bools.begin(), [] (double v) -> bool {return v != 0.0; });

        std::string result = InsertValue(obj, key, bools);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertObject(IJSONInsertObjectParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->contentsH);
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::string value = HandleAsString(p->contentsH);
        json objToInsert = json::parse(value);

        std::string result = InsertValue(obj, key, objToInsert);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertObjectArray(IJSONInsertObjectArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::vector<std::string> strings = WaveToStringArray(p->strWave);
        std::vector<json> objsToInsert(strings.size());
        std::transform(strings.cbegin(), strings.cend(), objsToInsert.begin(), [] (const auto& str) -> json {return json::parse(str); });

        std::string result = InsertValue(obj, key, objsToInsert);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONInsertNull(IJSONInsertNullParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    std::string obj = HandleAsString(p->objectH);
    std::string key = HandleAsString(p->keyH);
    if ((obj.empty()) || (key.empty())) {
        throw int(EXPECTED_STRING);
    }

    std::string result = InsertValue(obj, key, nullptr);
    p->resultH = StringAsHandle(result);
    return(0);					/* XFunc error code */
}

#pragma pack(2)		// All structures passed to Igor are two-byte aligned.
struct IJSONGetStringParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONGetStringParams IJSONGetStringParams;

struct IJSONGetStringArrayParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    waveHndl resultWave;
};
typedef struct IJSONGetStringArrayParams IJSONGetStringArrayParams;

struct IJSONGetNumberParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    double result;
};
typedef struct IJSONGetNumberParams IJSONGetNumberParams;

struct IJSONGetNumberArrayParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    waveHndl resultWave;
};
typedef struct IJSONGetNumberArrayParams IJSONGetNumberArrayParams;

struct IJSONGetBooleanParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    double result;
};
typedef struct IJSONGetBooleanParams IJSONGetBooleanParams;

struct IJSONGetBooleanArrayParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    waveHndl resultWave;
};
typedef struct IJSONGetBooleanArrayParams IJSONGetBooleanArrayParams;

struct IJSONGetObjectParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultH;
};
typedef struct IJSONGetObjectParams IJSONGetObjectParams;

struct IJSONGetObjectArrayParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    waveHndl resultWave;
};
typedef struct IJSONGetObjectArrayParams IJSONGetObjectArrayParams;

struct IJSONIsNullParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    double result;
};
typedef struct IJSONIsNullParams IJSONIsNullParams;

#pragma pack()		// Reset structure alignment to default.

extern "C"
int IJSONGetString(IJSONGetStringParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::string result = ReadValue<std::string>(obj, key);
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONGetStringArray(IJSONGetStringArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultWave = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }
        
        std::vector<std::string> strings = ReadValue<std::vector<std::string>>(obj, key);
        p->resultWave = StringArrayToWave(strings);
    });
}

extern "C"
int IJSONGetNumber(IJSONGetNumberParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        double result = ReadValue<double>(obj, key);
        p->result = result;
    });
}

extern "C"
int IJSONGetNumberArray(IJSONGetNumberArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultWave = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }
        
        std::vector<double> vals = ReadValue<std::vector<double>>(obj, key);
        p->resultWave = NumberArrayToWave(vals);
    });
}

extern "C"
int IJSONGetBoolean(IJSONGetBooleanParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        bool value = ReadValue<bool>(obj, key);
        p->result = value;
    });
}

extern "C"
int IJSONGetBooleanArray(IJSONGetBooleanArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultWave = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::vector<bool> result = ReadValue<std::vector<bool>>(obj, key);
        p->resultWave = BoolArrayToWave(result);
    });
}

extern "C"
int IJSONGetObject(IJSONGetObjectParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultH = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::string result = ReadValue<json>(obj, key).dump();
        p->resultH = StringAsHandle(result);
    });
}

extern "C"
int IJSONGetObjectArray(IJSONGetObjectArrayParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->resultWave = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        std::vector<json> objs = ReadValue<std::vector<json>>(obj, key);
        std::vector<std::string> strings(objs.size());
        std::transform(objs.cbegin(), objs.cend(), strings.begin(), [] (const json& j) -> std::string {return j.dump(); });
        p->resultWave = StringArrayToWave(strings);
    });
}

extern "C"
int IJSONIsNull(IJSONIsNullParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if ((obj.empty()) || (key.empty())) {
            throw int(EXPECTED_STRING);
        }

        json pObj = json::parse(obj);
        p->result = pObj.at(key).is_null();
    });
}

#pragma pack(2)		// All structures passed to Igor are two-byte aligned.
struct IJSONGetTopLevelKeysInObjectParams
{
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    waveHndl resultWave;
};
typedef struct IJSONGetTopLevelKeysInObjectParams IJSONGetTopLevelKeysInObjectParams;

extern "C"
int IJSONGetTopLevelKeysInObject(IJSONGetTopLevelKeysInObjectParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
    });
    p->resultWave = nullptr;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        if (obj.empty()) {
            throw int(EXPECTED_STRING);
        }

        json pObj = json::parse(obj);

        std::vector<std::string> keys;
        //for (const auto& it : pObj) {
        for (auto it = pObj.begin(); it != pObj.end(); ++it) {
            keys.push_back(it.key());
        }

        p->resultWave = StringArrayToWave(keys);
    });
}

#pragma pack(2)		// All structures passed to Igor are two-byte aligned.
struct IJSONKeyExistsParams
{
    Handle keyH;
    Handle objectH;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    double result;
};
typedef struct IJSONKeyExistsParams IJSONKeyExistsParams;

extern "C"
int IJSONKeyExists(IJSONKeyExistsParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
        WMDisposeHandle(p->keyH);
    });
    p->result = 0;
    return HandleExceptions([=] () {
        std::string obj = HandleAsString(p->objectH);
        std::string key = HandleAsString(p->keyH);
        if (obj.empty()) {
            throw int(EXPECTED_STRING);
        }

        json pObj = json::parse(obj);
        p->result = pObj.contains(key);
    });
}

#pragma pack(2)		// All structures passed to Igor are two-byte aligned.
struct IJSONEqualObjectsParams {
    Handle object1H;
    Handle object2H;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    double result;
};
typedef struct IJSONEqualObjectsParams IJSONEqualObjectsParams;

extern "C"
int IJSONEqualObjects(IJSONEqualObjectsParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->object1H);
        WMDisposeHandle(p->object2H);
    });
    return HandleExceptions([=]() {
        std::string obj1 = HandleAsString(p->object1H);
        std::string obj2 = HandleAsString(p->object1H);
        if ((obj1.empty()) || (obj2.empty())) {
            throw int(EXPECTED_STRING);
        }

        json pObj1 = json::parse(obj1);
        json pObj2 = json::parse(obj2);
        p->result = (pObj1 == pObj2);
    });
}

#pragma pack(2)		// All structures passed to Igor are two-byte aligned.
struct IJSONPrettyFormatParams {
	Handle objectH;
	UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
	Handle result;
};
typedef struct IJSONEqualObjectsParams IJSONEqualObjectsParams;

extern "C"
int IJSONPrettyFormat(IJSONPrettyFormatParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->objectH);
    });
	p->result = nullptr;
	return HandleExceptions([=]() {
        std::string obj = HandleAsString(p->objectH);
        if (obj.empty()) {
            throw int(EXPECTED_STRING);
        }
		json pObj = json::parse(obj);
		std::string formatted = pObj.dump(4);
		p->result = StringAsHandle(formatted);
	});
}

#pragma pack(2)		// All structures passed to Igor are two-byte aligned.
struct IJSONBase64EncodeParams
{
    waveHndl wave;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    Handle resultStr;
};
typedef struct IJSONBase64EncodeParams IJSONBase64EncodeParams;

struct IJSONBase64DecodeParams
{
    Handle str;
    UserFunctionThreadInfoPtr tp;   // Pointer to Igor private data.
    waveHndl resultWave;
};
typedef struct IJSONBase64DecodeParams IJSONBase64DecodeParams;
#pragma pack()		// Reset structure alignment to default.

extern "C"
int IJSONBase64Encode(IJSONBase64EncodeParams* p) {
    p->resultStr = nullptr;
    return HandleExceptions([=] () {
        waveHndl wave = p->wave;
        std::pair<char*, size_t> ptrAndSize = WaveDataPtrAndSize(wave);
        std::string encoded = base64_encode(reinterpret_cast<unsigned char*>(ptrAndSize.first), ptrAndSize.second);
        p->resultStr = StringAsHandle(encoded);
    });
}

extern "C"
int IJSONBase64Decode(IJSONBase64DecodeParams* p) {
    Finally fin([=]() {
        WMDisposeHandle(p->str);
    });
    p->resultWave = nullptr;
    return HandleExceptions([=] () {
        std::string encoded = HandleAsString(p->str);
        std::string decoded = base64_decode(encoded);
        p->resultWave = WaveWithData(decoded.c_str(), decoded.size());
    });
}

static XOPIORecResult
RegisterFunction()
{
    int funcIndex;

    funcIndex = (int)GetXOPItem(0);	/* which function invoked ? */
    switch (funcIndex) {
        case 0:
            return (XOPIORecResult)IJSONIsValidObject;
            break;
        case 1:
            return (XOPIORecResult)IJSONNewObject;
            break;
        case 2:
            return (XOPIORecResult)IJSONInsertString;
            break;
        case 3:
            return (XOPIORecResult)IJSONInsertStringArray;
            break;
        case 4:
            return (XOPIORecResult)IJSONInsertNumber;
            break;
        case 5:
            return (XOPIORecResult)IJSONInsertNumberArray;
            break;
        case 6:
            return (XOPIORecResult)IJSONInsertBoolean;
            break;
        case 7:
            return (XOPIORecResult)IJSONInsertBooleanArray;
            break;
        case 8:
            return (XOPIORecResult)IJSONInsertObject;
            break;
        case 9:
            return (XOPIORecResult)IJSONInsertObjectArray;
            break;
        case 10:
            return (XOPIORecResult)IJSONInsertNull;
            break;
        case 11:
            return (XOPIORecResult)IJSONGetString;
            break;
        case 12:
            return (XOPIORecResult)IJSONGetStringArray;
            break;
        case 13:
            return (XOPIORecResult)IJSONGetNumber;
            break;
        case 14:
            return (XOPIORecResult)IJSONGetNumberArray;
            break;
        case 15:
            return (XOPIORecResult)IJSONGetBoolean;
            break;
        case 16:
            return (XOPIORecResult)IJSONGetBooleanArray;
            break;
        case 17:
            return (XOPIORecResult)IJSONGetObject;
            break;
        case 18:
            return (XOPIORecResult)IJSONGetObjectArray;
            break;
        case 19:
            return (XOPIORecResult)IJSONIsNull;
            break;
        case 20:
            return (XOPIORecResult)IJSONGetTopLevelKeysInObject;
            break;
        case 21:
            return (XOPIORecResult)IJSONKeyExists;
            break;
        case 22:
            return (XOPIORecResult)IJSONEqualObjects;
            break;
        case 23:
            return (XOPIORecResult)IJSONBase64Encode;
            break;
        case 24:
            return (XOPIORecResult)IJSONBase64Decode;
            break;
		case 25:
			return (XOPIORecResult)IJSONPrettyFormat;
			break;
        default:
            throw std::logic_error("Missing in RegisterFunction()");
            break;
    }
    return 0;
}

/*	DoFunction()

    This will actually never be called because all of the functions use the direct method.
    It would be called if a function used the message method. See the XOP manual for
    a discussion of direct versus message XFUNCs.
*/
/*static int
DoFunction()
{
    int funcIndex;
    void *p;				/* pointer to structure containing function parameters and result
    int err;

    funcIndex = (int)GetXOPItem(0);	// which function invoked ?
    p = (void*)GetXOPItem(1);		// get pointer to params/result
    switch (funcIndex) {
        case 0:						// IgorJSONAdd(p1, p2)
            err = IgorJSONAdd((IgorJSONAddParams*)p);
            break;
        case 1:						// IgorJSONDiv(p1, p2)
            err = IgorJSONDiv((IgorJSONDivParams*)p);
            break;
        case 2:						// IgorJSONComplexConjugate(p1)
            err = IgorJSONComplexConjugate((IgorJSONComplexConjugateParams*)p);
            break;
    }
    return(err);
}*/

/*	XOPEntry()

    This is the entry point from the host application to the XOP for all messages after the
    INIT message.
*/

extern "C" void
XOPEntry(void)
{	
    XOPIORecResult result = 0;

    switch (GetXOPMessage()) {
        case FUNCTION:								/* our external function being invoked ? */
            //result = DoFunction();
            break;

        case FUNCADDRS:
            result = RegisterFunction();
            break;
    }
    SetXOPResult(result);
}

/*	XOPMain(ioRecHandle)

    This is the initial entry point at which the host application calls XOP.
    The message sent by the host must be INIT.
    
    XOPMain does any necessary initialization and then sets the XOPEntry field of the
    ioRecHandle to the address to be called for future messages.
*/

HOST_IMPORT int
XOPMain(IORecHandle ioRecHandle)			// The use of XOPMain rather than main means this XOP requires Igor Pro 6.20 or later
{	
    XOPInit(ioRecHandle);					// Do standard XOP initialization
    SetXOPEntry(XOPEntry);					// Set entry point for future calls
    
    if (igorVersion < 800) {
        SetXOPResult(OLD_IGOR);
        return EXIT_FAILURE;
    }
    
    SetXOPResult(0);
    return EXIT_SUCCESS;
}
