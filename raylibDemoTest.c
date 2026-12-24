#include <raylib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

#define ImageDirectory "./ElectricalComponetsImages"
#define ComponetPixelSize 32

typedef struct {

    Rectangle rect;
    Texture2D texture;
    Color color;

} ComponetUI;

typedef struct {

    char** fileNames;
    size_t count;
    size_t capacity;

} Files;

// Should be called inside the Begin - End (Drawing)
void DrawElectricalComponetButtonUI(ComponetUI comp){

    DrawRectangleRec(comp.rect,comp.color);
    DrawTexture(comp.texture,comp.rect.x,comp.rect.y,WHITE);

}

bool ButtonHovered(ComponetUI* comp,Vector2 mousePosition){
    if(CheckCollisionPointRec(mousePosition,comp->rect)){
        comp->color = RAYWHITE;
        return true;
    }
    comp->color = WHITE;
    return false;
}

// Should be called outside the Begin - End (Drawing)
bool ButtonClicked(Rectangle rect,Vector2 mousePosition){

    
return true;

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

        // Copy the name: d_name points into memory owned by the DIR stream,
        // which is reused by the next readdir() and freed by closedir().
        files.fileNames[i] = strdup(directoryEntry->d_name);
        if(files.fileNames[i] == NULL){
            printf("Failed to allocate memory for a filename");
            exit(1);
        }
        
        if(i > files.capacity - 1){

            files.capacity = 2 * files.capacity;
            files.fileNames = realloc(files.fileNames, files.capacity * sizeof(char *));
            if(files.fileNames == NULL){
                printf("Failed to reallocate memory for filenames");
                exit(1);
            }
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

Texture2D* GetComponetsTextures(Files files){

    Texture2D* textures = malloc(files.count * sizeof(Texture2D));
    if(textures == NULL){
        printf("Failed to allocate memory for the textures!");
        exit(1);
    }

    for(size_t i = 0; i<files.count; i++){

        Image img = LoadImage(JoinStrings(ImageDirectory,files.fileNames[i],'/'));

        Texture2D texture = LoadTextureFromImage(img);
        
        textures[i] = texture;

        UnloadImage(img);

    }

    return textures;

}


int main(){

    Files files  = GetDirectoryFiles(ImageDirectory);

    InitWindow(1000,600,"TestTitle");
    SetTargetFPS(60);

    Texture2D* textures = GetComponetsTextures(files);
    
    // ----
    // Todo add image for resistant capacitor coil. use a funciton with a forloop to initialize this stuff.
    ComponetUI DC_SourceUI = {
        .rect = {150,150,ComponetPixelSize,ComponetPixelSize},
        .texture = textures[0],
        .color = RED
    };


    char buffer[64];                                  // 1. you provide the memory
    snprintf(buffer, sizeof(buffer), "No position yet %f %f",-0.1,-0.1 );  // 2. write into it

    while(!WindowShouldClose()){

        Vector2 mousePosition = GetMousePosition();

        snprintf(buffer, sizeof(buffer), "%f %f",mousePosition.x,mousePosition.y);  // 2. write into it

        bool hovered = ButtonHovered(&DC_SourceUI,mousePosition);

        BeginDrawing();
            ClearBackground(WHITE);

            DrawFPS(925,0);

            DrawElectricalComponetButtonUI(DC_SourceUI);

            DrawText(buffer,300,100,22,BLACK);

            // DrawText("A sample test",100,100,10,RED);
            // DrawLine(150,150,250,250,GREEN);
            // DrawTexture(DC_SourceImageTexture,300,300,WHITE);

        EndDrawing();

    }

    CloseWindow();

    return 0;
}