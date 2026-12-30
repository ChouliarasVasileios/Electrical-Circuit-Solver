#ifndef RAYLIB_DEMO_TEST_H
#define RAYLIB_DEMO_TEST_H

#include <raylib.h>
#include <stdbool.h>
#include <stddef.h>
#include <uuid/uuid.h>

#define WindowWidth 1600
#define WindowHeight 900
#define FPS 60
#define ImageDirectory "./ElectricalComponetsImages"
#define ComponetPixelSize 32
#define ComponetPadx 5
#define ComponetPady 1
#define ComponetsInitLength 5
#define ComponetTerminalsLenght 3
#define ComponetTerminalsColor RED

// Forward Declaration

typedef struct ComponetUI ComponetUI;
typedef struct ComponetsArrayUI ComponetsArrayUI;

typedef struct {

    bool (*func) (int button);
    int button;

}OnClickCallback;

typedef enum{
    NONE,
    CAPACITOR,
    DC_SOURCE,
    GROUND,
    INDUCTOR,
    RESISTOR,
} ComponetType;

typedef struct{
    bool left;
    bool right;
    bool top;
    bool bottom;

    // Null ptr if bool is false or not connected to anything else yet
    // ComponetUI* leftComp;
    // ComponetUI* rightComp;
    // ComponetUI* topComp;
    // ComponetUI* bottomComp;

} Terminals;

struct ComponetUI {

    uuid_t id;
    Rectangle rect;
    Texture2D texture;
    Color color;
    ComponetType type;
    Terminals terminals;
    bool isInWorkSpace;

};

struct ComponetsArrayUI{
    ComponetUI* copms;
    size_t count;
    size_t capacity;
};

typedef struct{

    size_t index;
    ComponetsArrayUI* array;
    ComponetUI comp;

} ComponetUIMetadata;

typedef struct {

    char** fileNames;
    size_t count;
    size_t capacity;

} Files;


// Function declarations

// Vector helpers
Vector2 AddVector2(Vector2 a, Vector2 b);
Vector2 SubtractVector2(Vector2 a, Vector2 b);
Vector2 AbstoluteVector2(Vector2 a);

// Drawing: call between BeginDrawing and EndDrawing
void DrawComponetTerminals(ComponetUI* placedComp);
void DrawElectricalComponetUI(ComponetUI* comp);
void DrawElectricalComponetsUI(ComponetsArrayUI* array);
void DrawSelectFrame(Rectangle* selectFrame,Vector2 prePosition,Vector2 mousePosition,OnClickCallback* onclick);
void DrawWorkSpace(void);
void DrawInfo(Vector2 mousePosition);

// Mouse input and selection
bool ButtonHovered(ComponetUI* comp,Vector2 mousePosition);
bool isClicked(ComponetUI* comp,Vector2 mousePosition, OnClickCallback* onclick);
void SelectComponetOnClick(ComponetUIMetadata* outMetadata,ComponetsArrayUI* array, Vector2 mousePosition,OnClickCallback* onclick);
void SelectFromFrameComponets(ComponetsArrayUI* outComps,ComponetsArrayUI* array, Rectangle* frame);

// Componets
Terminals GetComponetTerminalsByType(ComponetType type);
ComponetType ToComponetType(char* filename);
void MoveComponetAt(ComponetUI* comp,Vector2 position);
void MoveComponetsAt(ComponetsArrayUI* array,Vector2 position);
void MoveComponetBy(ComponetUI* comp,Vector2 step);
void MoveComponetsBy(ComponetsArrayUI* array,Vector2 step, OnClickCallback* onclick);
void ChangeColorComponets(ComponetsArrayUI* array);
ComponetUIMetadata InitComponetUIMetadata(void);
ComponetsArrayUI InitElectricalComponets(void);

// Componet arrays
ComponetsArrayUI InitArrayUI(void);
long IsOnArrayUI_Index(ComponetsArrayUI* array, ComponetUI* comp);
void AddToArrayUI(ComponetsArrayUI* array, ComponetUI comp, bool newId);
void UpdateArrayUI(ComponetsArrayUI* array, ComponetUI* comp);
void UpdateMultipleArrayUI(ComponetsArrayUI* array, ComponetsArrayUI* updateComp);
void RemoveFromArrayUI(ComponetsArrayUI* array, ComponetUI* comp);
void AddComponetToWorkSpaceArrayUI(ComponetsArrayUI* workSpaceCompsArray, ComponetUI selectedComp, OnClickCallback* onclick);
void RemoveComponetFromWorkSpaceArrayUI(ComponetsArrayUI* array,ComponetUIMetadata* compMetadata);

// Files and textures
Files GetDirectoryFiles(char* strDirectory);
Texture2D GetComponetsTexture(char* filename);
Texture2D* GetComponetsTextures(Files files);

// Strings
size_t StringLen(char* str);
char* JoinStrings(char* str1, char* str2, char sep);
char* SubString(char * str, size_t start,size_t end);
char** Split(char* str,char sep);

#endif
