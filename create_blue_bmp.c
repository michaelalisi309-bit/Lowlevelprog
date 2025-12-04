#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)

/* BMP File Header - 14 bytes */
typedef struct {
    unsigned short bfType;      /* Magic identifier: 0x4D42 */
    unsigned int   bfSize;      /* File size in bytes */
    unsigned short bfReserved1; /* Reserved */
    unsigned short bfReserved2; /* Reserved */
    unsigned int   bfOffBits;   /* Offset to image data in bytes */
} BMPFileHeader;

/* BMP Info Header - 40 bytes */
typedef struct {
    unsigned int   biSize;          /* Header size in bytes */
    int            biWidth;         /* Width of image */
    int            biHeight;        /* Height of image */
    unsigned short biPlanes;        /* Number of color planes */
    unsigned short biBitCount;      /* Number of bits per pixel */
    unsigned int   biCompression;   /* Compression type */
    unsigned int   biSizeImage;     /* Image size in bytes */
    int            biXPelsPerMeter; /* Pixels per meter X */
    int            biYPelsPerMeter; /* Pixels per meter Y */
    unsigned int   biClrUsed;       /* Number of colors used */
    unsigned int   biClrImportant;  /* Important colors */
} BMPInfoHeader;

/* Color palette entry - 4 bytes */
typedef struct {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char reserved;
} RGBQuad;

#pragma pack(pop)

int main() {
    FILE *file;
    BMPFileHeader fileHeader;
    BMPInfoHeader infoHeader;
    RGBQuad palette[256];
    unsigned char *imageData;
    int width = 400;
    int height = 400;
    int rowSize;
    int imageSize;
    int i, j;
    
    /* Calculate row size (must be multiple of 4 bytes) */
    rowSize = ((width * 8 + 31) / 32) * 4;  /* For 8-bit (256-color) BMP */
    imageSize = rowSize * height;
    
    /* Initialize BMP File Header */
    fileHeader.bfType = 0x4D42;  /* 'BM' */
    fileHeader.bfSize = 14 + 40 + 256 * 4 + imageSize;
    fileHeader.bfReserved1 = 0;
    fileHeader.bfReserved2 = 0;
    fileHeader.bfOffBits = 14 + 40 + 256 * 4;  /* Header + palette */
    
    /* Initialize BMP Info Header */
    infoHeader.biSize = 40;
    infoHeader.biWidth = width;
    infoHeader.biHeight = height;
    infoHeader.biPlanes = 1;
    infoHeader.biBitCount = 8;  /* 8 bits per pixel (256 colors) */
    infoHeader.biCompression = 0;  /* No compression */
    infoHeader.biSizeImage = imageSize;
    infoHeader.biXPelsPerMeter = 0;
    infoHeader.biYPelsPerMeter = 0;
    infoHeader.biClrUsed = 256;
    infoHeader.biClrImportant = 0;
    
    /* Initialize palette - create 256 colors */
    /* We'll set up a standard palette and make sure blue is at a specific index */
    memset(palette, 0, sizeof(palette));
    
    /* Create a simple grayscale palette for indices 0-255 */
    for (i = 0; i < 256; i++) {
        palette[i].red = i;
        palette[i].green = i;
        palette[i].blue = i;
        palette[i].reserved = 0;
    }
    
    /* Set index 255 to pure blue (0, 0, 255) */
    palette[255].red = 0;
    palette[255].green = 0;
    palette[255].blue = 255;
    palette[255].reserved = 0;
    
    /* Allocate memory for image data */
    imageData = (unsigned char *)malloc(imageSize);
    if (imageData == NULL) {
        printf("Error: Unable to allocate memory for image data\n");
        return 1;
    }
    
    /* Fill image data with blue color (index 255 in our palette) */
    memset(imageData, 255, imageSize);
    
    /* Open file for writing */
    file = fopen("output.bmp", "wb");
    if (file == NULL) {
        printf("Error: Unable to create file\n");
        free(imageData);
        return 1;
    }
    
    /* Write BMP File Header */
    fwrite(&fileHeader, sizeof(BMPFileHeader), 1, file);
    
    /* Write BMP Info Header */
    fwrite(&infoHeader, sizeof(BMPInfoHeader), 1, file);
    
    /* Write Color Palette */
    fwrite(palette, sizeof(RGBQuad), 256, file);
    
    /* Write Image Data (BMP stores image bottom-up) */
    fwrite(imageData, 1, imageSize, file);
    
    /* Close file and free memory */
    fclose(file);
    free(imageData);
    
    printf("Successfully created output.bmp - 400x400 blue image (256-color BMP)\n");
    
    return 0;
}
