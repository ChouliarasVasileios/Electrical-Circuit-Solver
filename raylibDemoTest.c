#include <raylib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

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

typedef enum{
    NONE,
    CAPACITOR,
    DC_SOURCE,
    GROUND,
    INDUCTOR,
    RESISTOR,
    END             // marks the end of a ComponetUI array, not a real componet
} ComponetType;


typedef struct{
    bool left;
    bool right;
    bool top;
    bool bottom;
} Terminals;

typedef struct {

    Rectangle rect;
    Texture2D texture;
    Color color;
    ComponetType type;
    Terminals terminals;

} ComponetUI;

typedef struct{
    ComponetUI* copms;
    size_t count;
    size_t capacity;
}ComponetsArrayUI;

typedef struct {

    char** fileNames;
    size_t count;
    size_t capacity;

} Files;


Terminals GetComponetTerminalsByType(ComponetType type){
    switch (type){
        case CAPACITOR:
            return (Terminals){true,true,false,false};
        case DC_SOURCE:
            return (Terminals){true,true,false,false};
        case GROUND:
            return (Terminals){false,false,true,false};
        case INDUCTOR:
            return (Terminals){true,true,false,false};
        case RESISTOR:
            return (Terminals){true,true,false,false};
        default:
            return (Terminals){false,false,false,false};
    }
}

void DrawComponetTerminals(ComponetUI placedComp){

    if(placedComp.terminals.left){
        Vector2 center = {
            .x = placedComp.rect.x,
            .y = placedComp.rect.y + ComponetPixelSize/2
        };
        DrawCircleV(center,ComponetTerminalsLenght,ComponetTerminalsColor);
    }

    if(placedComp.terminals.right){
        Vector2 center = {
            .x = placedComp.rect.x + ComponetPixelSize,
            .y = placedComp.rect.y + ComponetPixelSize/2
        };
        DrawCircleV(center,ComponetTerminalsLenght,ComponetTerminalsColor);
    }

    if(placedComp.terminals.top){
        Vector2 center = {
            .x = placedComp.rect.x + ComponetPixelSize/2,
            .y = placedComp.rect.y
        };
        DrawCircleV(center,ComponetTerminalsLenght,ComponetTerminalsColor);
    }

    if(placedComp.terminals.bottom){
        Vector2 center = {
            .x = placedComp.rect.x + ComponetPixelSize/2,
            .y = placedComp.rect.y + ComponetPixelSize
        };
        DrawCircleV(center,ComponetTerminalsLenght,ComponetTerminalsColor);
    }
}


// Should be called inside the Begin - End (Drawing)
void DrawElectricalComponetUI(ComponetUI* comp){

    DrawRectangleRec(comp->rect,comp->color);
    DrawTexture(comp->texture,comp->rect.x,comp->rect.y,WHITE);
}


void DrawElectricalComponetsUI(ComponetsArrayUI* array){

    for(size_t i = 0; i < array->count; ++i){
        DrawElectricalComponetUI(&array->copms[i]);
    }

    return;
}

void DrawMovingElectricalComponetUI(ComponetUI* comp, Vector2 mousePosition){

    if(comp->type == NONE){
        return; // Do nothing;
    }

    comp->rect.x = mousePosition.x;
    comp->rect.y = mousePosition.y;
    DrawElectricalComponetUI(comp);
    
}

//Passed by reference in case the array grew to much
// void DrawPlacedElectricalComponetButtonUI(ComponetsArrayUI* placedCompsArray){

//     for(size_t i = 0; i < placedCompsArray->count; ++i){
//         Rectangle rectPosition = placedCompsArray->copms[i].rect;
//         Vector2 position = {
//             .x = rectPosition.x,
//             .y = rectPosition.y
//         };
//         DrawMovingElectricalComponetButtonUI(&placedCompsArray->copms[i],position);
//         DrawComponetTerminals(placedCompsArray->copms[i]);
//     }

// }

bool ButtonHovered(ComponetUI* comp,Vector2 mousePosition){
    if(CheckCollisionPointRec(mousePosition,comp->rect)){
        comp->color = RAYWHITE;
        return true;
    }
    comp->color = WHITE;
    return false;
}

void ButtonsHovered(ComponetUI* comps,size_t lenght, Vector2 mousePosition){

    for(size_t i = 0; i < lenght; ++i){
        ButtonHovered(&comps[i],mousePosition);
    }

    return;
}

// Should be called outside the Begin - End (Drawing)
bool ButtonClicked(ComponetUI* comp,Vector2 mousePosition){

    if(ButtonHovered(comp, mousePosition) && IsMouseButtonReleased(0)){
        return true;
    }
    return false;
}

bool ButtonIsPressed(ComponetUI* comp, Vector2 mousePosition){

    if(ButtonHovered(comp, mousePosition) && IsMouseButtonDown(0)){
        return true;
    }
    return false;
    
}


ComponetUI ButtonsClicked(ComponetsArrayUI* array, Vector2 mousePosition){

    for(size_t i = 0; i < array->count; ++i){
        
        if(ButtonClicked(&array->copms[i],mousePosition)){
            array->copms[i].color = WHITE; // TODO: Reset Color to default | Temp solution
            return array->copms[i];
        }
    }

    return (ComponetUI) {
        .type = NONE,
    };
}

void GetSelectedComponetUI(ComponetUI* selectedComp,ComponetsArrayUI* array,Vector2 mousePosition){

    ComponetUI clickedComp = ButtonsClicked(array,mousePosition);

    if(clickedComp.type != NONE){
        *selectedComp = clickedComp;
    }

}

ComponetsArrayUI InitArrayUI(void){

    ComponetsArrayUI array = {
        .copms = malloc(sizeof(ComponetUI)*ComponetsInitLength),
        .count = 0,
        .capacity = ComponetsInitLength
    };

    if(array.copms == NULL){
        printf("Failed to allocate memory for the array - InitArray\n");
        exit(1);
    }

    return array;
}

void AddToArrayUI(ComponetsArrayUI* array, ComponetUI comp){
    
    // Resize the Array if need it
    if(array->count >= array->capacity){
        array->capacity = array->capacity * 2;
        array->copms = realloc(array->copms,sizeof(ComponetUI)*array->capacity);
    }

    // Then Add it to the array
    array->copms[array->count] = comp;

    ++array->count;

}


// void AddComponetsToPlacedArray(ComponetsArrayUI* placedCompsArray, ComponetUI selectedComp,Vector2 mousePosition){

//     if(selectedComp.type != NONE && IsMouseButtonReleased(1)){

//         if(placedCompsArray->count >= placedCompsArray->capacity){
//             placedCompsArray->capacity = placedCompsArray->capacity * 2;
//             placedCompsArray->copms = realloc(placedCompsArray->copms,sizeof(ComponetUI)*placedCompsArray->capacity);
//         }

//         // Modify the position to the current position
//         selectedComp.rect.x = mousePosition.x;
//         selectedComp.rect.y = mousePosition.y;

//         // Then add it to the array
//         placedCompsArray->copms[placedCompsArray->count] = selectedComp;

//         ++placedCompsArray->count;
//     }

// }

// Need to remove an item from the array and then shift left all the other items to fix the indexing
// reduce the count
// void PopComponetFromPlaceArray(PlacedComponetsArrayUI* placedCompsArray, ComponetUI selectedComp,size_t selectedCompIndex){

// }

Files GetDirectoryFiles(char* strDirectory){

    Files files;
    files.count = 0;
    files.capacity = 10;
    files.fileNames = malloc(files.capacity*sizeof(char *));

    if(files.fileNames == NULL){
        printf("Failed to allocate memory for filenames");
        exit(1);
    }

    struct dirent *directoryEntry;

    DIR *DirectoryPointer = opendir(strDirectory);

    if(DirectoryPointer == NULL){

        printf("Could not open currect directory");
        exit(1);
    }

    size_t i = 0;
    while((directoryEntry = readdir(DirectoryPointer)) != NULL ){

        if(strcmp(directoryEntry->d_name,".") == 0 || strcmp(directoryEntry->d_name, "..") == 0){continue;}


        if(i > files.capacity - 1){

            files.capacity = 2 * files.capacity;
            files.fileNames = realloc(files.fileNames, files.capacity * sizeof(char *));
            if(files.fileNames == NULL){
                printf("Failed to reallocate memory for filenames");
                exit(1);
            }
        }

        // Copy the name: d_name points into memory owned by the DIR stream,
        // which is reused by the next readdir() and freed by closedir().
        files.fileNames[i] = strdup(directoryEntry->d_name);
        if(files.fileNames[i] == NULL){
            printf("Failed to allocate memory for a filename");
            exit(1);
        }
        
        i++;
        files.count = i;
    }
    closedir(DirectoryPointer);
    return files;
}

size_t StringLen(char* str){
    size_t i = 0;
    while(!(str[i]=='\0')){
        i++;
    }
    return i;
}

char* JoinStrings(char* str1, char* str2, char sep){

    size_t len = StringLen(str1) + StringLen(str2) + 2;

    char * buffer = malloc(len* sizeof(char));
    if(buffer == NULL){
        printf("Failed to allocate memory for string buffer");
        exit(1);
    }

    snprintf(buffer, len*sizeof(char), "%s%c%s",str1,sep,str2);
    return buffer;
}

char* SubString(char * str, size_t start,size_t end){
    
    if(end < start || end > StringLen(str) || start > StringLen(str) || end == start){
        printf("Invalid indexing!");
        exit(1);
    }

    char* outStr = malloc(sizeof(char)*(end - start + 1));
    if(outStr == NULL){
        printf("Failed to allocate memory for Substring");
        exit(1);
    }

    size_t j = 0;
    for(size_t i = 0; i < StringLen(str);++i){

        if(i < start || i >= end){
            continue;
        }
        outStr[j] = str[i];
        ++j;
    }
    outStr[j] = '\0';
    return outStr;
}

// Split the str sequence until it reach the first character from left to right
// TODO : Generic Split to split for all the occured sep characters
char** Split(char* str,char sep){

    char** outStrArr = malloc(2 * sizeof(char *));
    if(outStrArr == NULL){
        printf("Failed to Allocate memory for **outStrArr");
        exit(1);
    }

    size_t endIndex = 0;

    for(size_t i = 0; i < StringLen(str);++i){
        if(str[i] == sep){

            if(i == 0 || i == StringLen(str)){
                printf("Sep should not be an edge char");
                exit(1);
            }

            endIndex = i;
            break;
        }
    }

    if(endIndex == 0){
        printf("Sep %c not found int str %s",sep,str);
    }


    outStrArr[0] = SubString(str,0,endIndex);
    outStrArr[1] = SubString(str,endIndex,StringLen(str));

    return outStrArr;
}

Texture2D GetComponetsTexture(char* filename){

    Image img = LoadImage(JoinStrings(ImageDirectory,filename,'/'));

    Texture2D texture = LoadTextureFromImage(img);

    UnloadImage(img);

    return texture;
}

Texture2D* GetComponetsTextures(Files files){

    Texture2D* textures = malloc(files.count * sizeof(Texture2D));
    if(textures == NULL){
        printf("Failed to allocate memory for the textures!");
        exit(1);
    }

    for(size_t i = 0; i<files.count; i++){

        textures[i] = GetComponetsTexture(files.fileNames[i]);
    }

    return textures;

}

// Maps an image file name to its type, e.g. "Capacitor32.png" -> CAPACITOR
ComponetType ToComponetType(char* filename){

    // "Capacitor32.png" -> "Capacitor" and "32.png"
    char** parts = Split(filename,'3');
    char* name = parts[0];

    ComponetType type;

    if(strcmp(name,"Capacitor") == 0) type = CAPACITOR;
    else if(strcmp(name,"DC_Source") == 0) type = DC_SOURCE;
    else if(strcmp(name,"Ground") == 0) type = GROUND;
    else if(strcmp(name,"Inductor") == 0) type = INDUCTOR;
    else if(strcmp(name,"Resistor") == 0) type = RESISTOR;
    else type = NONE;

    free(parts[0]);
    free(parts[1]);
    free(parts);

    return type;
}

ComponetsArrayUI InitElectricalComponets(){

    Files files  = GetDirectoryFiles(ImageDirectory);

    ComponetUI comp;

    ComponetsArrayUI componetsPalette = InitArrayUI();

    for(size_t i = 0; i < files.count; ++i){

        comp = (ComponetUI) {
            .rect = {i*(ComponetPixelSize + ComponetPadx),ComponetPady,ComponetPixelSize,ComponetPixelSize},
            .texture = GetComponetsTexture(files.fileNames[i]),
            .color = RED,
            .type = ToComponetType(files.fileNames[i]),
            .terminals = GetComponetTerminalsByType(ToComponetType(files.fileNames[i]))
        };

        AddToArrayUI(&componetsPalette,comp);

    }

    return componetsPalette;
}



void DrawWorkSpace(void){
    // TODO : make only the componets to be on the workspace not everywhere
}

void DrawInfo(Vector2 mousePosition){
    char buffer[12];
    snprintf(buffer, sizeof(char)*12, "(%4.f,%4.f)",mousePosition.x,mousePosition.y);  // 2. write into it
    DrawText(buffer,WindowWidth - 120,WindowHeight - 20,20,BLACK);
    DrawFPS(WindowWidth-75,0);
}

int main(){

    InitWindow(WindowWidth,WindowHeight,"Simple Electrical Circuit Solver");
    SetTargetFPS(FPS);

    ComponetsArrayUI componets =  InitElectricalComponets();

    ComponetsArrayUI placedCompsArray = {
        .copms = malloc(sizeof(ComponetUI)*ComponetsInitLength),
        .count = 0,
        .capacity = ComponetsInitLength
    };

    ComponetUI selectedComp;
    // ComponetUI selectedPlacedComp;

    while(!WindowShouldClose()){

        Vector2 mousePosition = GetMousePosition();

        GetSelectedComponetUI(&selectedComp,&componets,mousePosition);

        // AddComponetsToPlacedArray(&placedCompsArray,selectedComp,mousePosition);

        if(IsKeyReleased(KEY_R)){
            selectedComp = (ComponetUI){.type = NONE};
        }

        BeginDrawing();
            ClearBackground(WHITE);

            DrawInfo(mousePosition);

            // Drawing the Palette of Electrical Componets
            DrawElectricalComponetsUI(&componets);

            // Draw the selected Electrical Componet
            DrawMovingElectricalComponetUI(&selectedComp,mousePosition);

            // DrawPlacedElectricalComponetButtonUI(&placedCompsArray);


        EndDrawing();

    }

    CloseWindow();

    return 0;
}