#include "raylibDemoTest.h"
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

Vector2 AddVector2(Vector2 a, Vector2 b){
    return (Vector2){
        .x = a.x + b.x,
        .y = a.y + b.y
    };
}

Vector2 SubtractVector2(Vector2 a, Vector2 b){

    return (Vector2){
        .x = a.x - b.x,
        .y = a.y - b.y
    };
}

Vector2 AbstoluteVector2(Vector2 a){
    if(a.x < 0){
        a.x = -a.x;
    }

    if(a.y < 0){
        a.y = -a.y;
    }

    return a;
}

Terminals InitTerminalArray(size_t size){

    Terminals terminalsArray = {
        .terminals = malloc(sizeof(Terminal)*size),
        .count = 0,
        .capacity = size
    };

    if(terminalsArray.terminals == NULL){
        printf("Failed to Allocate terminals!\n");
        exit(1);
    }

    return terminalsArray;
}

// The position is relative to the top-left corner of the componet
void SetTerminalPosition(Terminal* terminal, TerminalEnum terminalEnum){

    terminal->side = terminalEnum;

    switch (terminalEnum){
        case LEFT:
            terminal->pos = (Vector2){0,ComponetPixelSize/2};
            break;
        case RIGHT:
            terminal->pos = (Vector2){ComponetPixelSize,ComponetPixelSize/2};
            break;
        case TOP:
            terminal->pos = (Vector2){ComponetPixelSize/2,0};
            break;
        case BOTTOM:
            terminal->pos = (Vector2){ComponetPixelSize/2,ComponetPixelSize};
            break;
        case NO_TERMINAL:
        default:
            terminal->pos = (Vector2){0,0};
            break;
    }

}

Terminals GetComponetTerminalsByType(ComponetType type){

    Terminals array = {.terminals = NULL, .count = 0, .capacity = 0};

    switch (type){
        // Componets with a left and a right terminal
        case CAPACITOR:
        case DC_SOURCE:
        case INDUCTOR:
        case RESISTOR:
            array = InitTerminalArray(2);
            SetTerminalPosition(&array.terminals[0],LEFT);
            SetTerminalPosition(&array.terminals[1],RIGHT);
            array.count = 2;
            break;
        case GROUND:
            array = InitTerminalArray(1);
            SetTerminalPosition(&array.terminals[0],TOP);
            array.count = 1;
            break;
        default:
            break; // No terminals
    }

    return array;
}

// The terminal positions are relative, so add the position of the componet
void DrawComponetTerminals(Terminals* terminals, Vector2 componetPosition){

    for(size_t i = 0; i < terminals->count; ++i){
        Vector2 center = AddVector2(componetPosition,terminals->terminals[i].pos);
        DrawCircleV(center,ComponetTerminalsLenght,ComponetTerminalsColor);
    }
}

// Should be called inside the Begin - End (Drawing)
void DrawElectricalComponetUI(ComponetUI* comp){

    if(comp->type == NONE){
        return; // Do nothing;
    }

    DrawRectangleRec(comp->rect,comp->color);
    DrawTexture(comp->texture,comp->rect.x,comp->rect.y,WHITE);
    if(comp->isInWorkSpace){
        DrawComponetTerminals(&comp->terminals,(Vector2){comp->rect.x,comp->rect.y});
    }
}

void DrawElectricalComponetsUI(ComponetsArrayUI* array){

    if(array->count < 1){
        return;
    }

    for(size_t i = 0; i < array->count; ++i){
        DrawElectricalComponetUI(&array->copms[i]);
    }

    return;
}

void DrawSelectFrame(Rectangle* selectFrame,Vector2 prePosition,Vector2 mousePosition,OnClickCallback* onclick){

    // Not dragging: return an empty frame
    if(!onclick->func(onclick->button)){
        *selectFrame = (Rectangle){0,0,0,0};
        return;
    }

    // The size is always positive
    Vector2 size = AbstoluteVector2(SubtractVector2(mousePosition,prePosition));

    // The top-left corner is the smaller x and the smaller y
    Rectangle frame = {
        .x = (mousePosition.x < prePosition.x) ? mousePosition.x : prePosition.x,
        .y = (mousePosition.y < prePosition.y) ? mousePosition.y : prePosition.y,
        .width = size.x,
        .height = size.y
    };

    DrawRectangleRec(frame,Fade(BLUE,0.3f));
    DrawRectangleLinesEx(frame,1,BLUE);

    *selectFrame = frame;

    return;
}

// bool TerminalHovered(ComponetUI comp,Vector2 mousePosition){
//     CheckCollisionPointCircle
// }

bool ButtonHovered(ComponetUI* comp,Vector2 mousePosition){
    if(CheckCollisionPointRec(mousePosition,comp->rect)){
        comp->color = RAYWHITE;
        return true;
    }
    comp->color = WHITE;
    return false;
}

// Should be called outside the Begin - End (Drawing)
bool isClicked(ComponetUI* comp,Vector2 mousePosition, OnClickCallback* onclick){

    if(ButtonHovered(comp, mousePosition) && onclick->func(onclick->button)){
        return true;
    }
    return false;
}

void SelectComponetOnClick(ComponetUIMetadata* outMetadata,ComponetsArrayUI* array, Vector2 mousePosition,OnClickCallback* onclick){

    for(size_t i = 0; i < array->count; ++i){
        
        if(isClicked(&array->copms[i],mousePosition,onclick)){
            array->copms[i].color = WHITE; // TODO: Reset Color to default | Temp solution
            
            (*outMetadata) = (ComponetUIMetadata){
                .index = i,
                .array = array,
                .comp = array->copms[i]
            };

        }
    }

    return;
}

void SelectFromFrameComponets(ComponetsArrayUI* outComps,ComponetsArrayUI* array, Rectangle* frame){

    if(array->count < 1 || (frame->height == 0 && frame->width == 0)){
        return;
    }
    
    for(size_t i = 0; i < array->count; ++i){

        if(CheckCollisionRecs(*frame,array->copms[i].rect)){
            AddToArrayUI(outComps,array->copms[i],false);
        }
    }

    return;
}

void MoveComponetAt(ComponetUI* comp,Vector2 position){

    if(comp->type == NONE){
        return; // Do Nothing
    }

    comp->rect.x = position.x;
    comp->rect.y = position.y;

}

void MoveComponetsAt(ComponetsArrayUI* array,Vector2 position){

    if(array->count < 1){
        return;
    }

    for(size_t i = 0; i < array->count; ++i){
        MoveComponetAt(&array->copms[i],position);
    }

}

void MoveComponetBy(ComponetUI* comp,Vector2 step){// TODO: May need modification to pass the onClick callback

    if(comp->type == NONE){
        return; // Do Nothing
    }

    comp->rect.x = comp->rect.x + step.x;
    comp->rect.y = comp->rect.y + step.y;

}

void MoveComponetsBy(ComponetsArrayUI* array,Vector2 step, OnClickCallback* onclick){

    if(array->count < 1){
        return;
    }

    if(onclick->func(onclick->button)){

        for(size_t i = 0; i < array->count; ++i){
            
            MoveComponetBy(&array->copms[i],step);
        }
    }
}

void ChangeColorComponets(ComponetsArrayUI* array){
    if(array->count < 1){
        return;
    }

    for(size_t i = 0; i < array->count; ++i){
        array->copms[i].color = YELLOW;
    }
}

ComponetUIMetadata InitComponetUIMetadata(void){

    return (ComponetUIMetadata){
        .index = -1,
        .array = NULL,
        .comp = (ComponetUI){.type = NONE}
    };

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

long IsOnArrayUI_Index(ComponetsArrayUI* array, ComponetUI* comp){

    for(size_t i = 0; i < array->count;++i){
        if(uuid_compare(array->copms[i].id,comp->id) == 0){
            return i;
        }
    }

    return -1;// Not found
    
}

void UpdateArrayUI(ComponetsArrayUI* array, ComponetUI* comp){

    long index = IsOnArrayUI_Index(array,comp);
    if(array->count < 1 || index < 0 || (size_t)index >= array->count){
        return;
    }

    array->copms[index] = *comp;

    return;
}

void UpdateMultipleArrayUI(ComponetsArrayUI* array, ComponetsArrayUI* updateComp){

    for(size_t i = 0; i < updateComp->count;++i){
        UpdateArrayUI(array,&updateComp->copms[i]);
    }


}

void AddToArrayUI(ComponetsArrayUI* array, ComponetUI comp, bool newId){
    
    // Resize the Array if need it
    if(array->count >= array->capacity){
        array->capacity = array->capacity * 2;
        array->copms = realloc(array->copms,sizeof(ComponetUI)*array->capacity);
    }

    // Generate New UUID before add it to array - Only False when you want to copy a componet from another array
    if(newId){
        uuid_generate(comp.id);
    }

    // Then Add it to the array
    array->copms[array->count] = comp;

    ++array->count;

}

void RemoveFromArrayUI(ComponetsArrayUI* array, ComponetUI* comp){

    // Invalid data or the comp not in the array or type conversion failed
    long index = IsOnArrayUI_Index(array,comp);
    if(array->count < 1 || index < 0 || (size_t)index >= array->count){
        return;
    }

    for(size_t i = index; i < array->count - 1; ++i){

        // Shift left
        array->copms[i] = array->copms[i + 1];

    }

    --array->count;

    return;

}

void AddComponetToWorkSpaceArrayUI(ComponetsArrayUI* workSpaceCompsArray, ComponetUI selectedComp, OnClickCallback* onclick){

    if(selectedComp.type == NONE){
        return; // Do nothing
    }

    if(onclick->func(onclick->button)){

        selectedComp.isInWorkSpace = true;
        AddToArrayUI(workSpaceCompsArray,selectedComp,true);
    }

}

void RemoveComponetFromWorkSpaceArrayUI(ComponetsArrayUI* array,ComponetUIMetadata* compMetadata){

    // Skip
    if(compMetadata->comp.type == NONE){
        return;
    }

    RemoveFromArrayUI(array,&compMetadata->comp);

    // Is not part of the array anymore
    compMetadata->index = -1;
    compMetadata->array = NULL;
    compMetadata->comp.isInWorkSpace = false;

}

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
            .terminals = GetComponetTerminalsByType(ToComponetType(files.fileNames[i])),
            .isInWorkSpace = false
        };

        AddToArrayUI(&componetsPalette,comp,true);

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

    ComponetsArrayUI workSpaceCompsArray = InitArrayUI();

    OnClickCallback selectCallback = {
        .func = IsMouseButtonReleased,
        .button = 0
    };

    OnClickCallback selectFrameCallback = {
        .func = IsMouseButtonDown,
        .button = 0
    };

    OnClickCallback addToWorkSpaceCallback = {
        .func = IsMouseButtonReleased,
        .button = 1
    };

    OnClickCallback MoveMultipleComponetsCallback = {
        .func = IsMouseButtonDown,
        .button = 1
    };
    ComponetUIMetadata selectedCompMetadata = InitComponetUIMetadata();

    ComponetsArrayUI selectedComponets = InitArrayUI();

    Rectangle selectFrame = {0,0,0,0};
    Vector2 prePosition = {0,0};

    while(!WindowShouldClose()){

        // Should Do only the computation

        Vector2 mousePosition = GetMousePosition();
        // Draw The Select Frame
        if(IsMouseButtonPressed(0) || IsMouseButtonPressed(1)){
            prePosition = mousePosition;
        }

        if(IsMouseButtonReleased(1)){
            // After the Componets Is move clear the Select Array
            free(selectedComponets.copms);
            selectedComponets = InitArrayUI();
        }

        // Select the Palette Commponet
        SelectComponetOnClick(&selectedCompMetadata,&componets,mousePosition,&selectCallback);
        MoveComponetAt(&selectedCompMetadata.comp,mousePosition);

        // Add Palette Componet to WorkSpace to be drawn based on the action
        AddComponetToWorkSpaceArrayUI(&workSpaceCompsArray,selectedCompMetadata.comp,&addToWorkSpaceCallback);

        // Select The WorkSpace Componet 
        SelectComponetOnClick(&selectedCompMetadata,&workSpaceCompsArray,mousePosition,&selectCallback);
        MoveComponetAt(&selectedCompMetadata.comp,mousePosition);
        UpdateArrayUI(&workSpaceCompsArray,&selectedCompMetadata.comp);

        SelectFromFrameComponets(&selectedComponets,&workSpaceCompsArray,&selectFrame);
        ChangeColorComponets(&selectedComponets);
        MoveComponetsBy(&selectedComponets,GetMouseDelta(),&MoveMultipleComponetsCallback);
        UpdateMultipleArrayUI(&workSpaceCompsArray,&selectedComponets);

        // Clear the Selected Componet
        if(IsKeyReleased(KEY_R)){
            selectedCompMetadata = InitComponetUIMetadata();
        }

        // Should do Only the Drawing
        BeginDrawing();
            ClearBackground(WHITE);

            DrawInfo(mousePosition);

            // Drawing the Palette of Electrical Componets or the Selecte Componet from The WorkSpace
            DrawElectricalComponetsUI(&componets);

            // Draw the selected Electrical Componet (From Palette)
            DrawElectricalComponetUI(&selectedCompMetadata.comp);

            // Draw the WorkSpace Componets
            DrawElectricalComponetsUI(&workSpaceCompsArray);

            if(selectedCompMetadata.comp.type == NONE){

                // Draw the Select Frame
                DrawSelectFrame(&selectFrame,prePosition,mousePosition,&selectFrameCallback);

            }

        EndDrawing();

    }

    CloseWindow();

    return 0;
}