///////////////////////////////////////////////////////////////////////////////
// Aurora Imaging Library
// Filename:    SemiOcr.cpp
//
// Description: This example first performs an automatic background subtraction using
//              morphological operations before reading a string composed of SEMI fonts.
//
// © 1992-2026 Zebra Technologies Corp. and/or its affiliates
// All Rights Reserved
///////////////////////////////////////////////////////////////////////////////

#include <AIL.h>

///****************************************************************************
// Constants.
//*****************************************************************************
#define NUMBER_OF_CLOSE_ITERATIONS                10
#define NB_CHAR                                   13
#define EXAMPLE_OCR_PATH                          M_IMAGE_PATH AIL_TEXT("SemiOcr/")

// Source image files. 
const AIL_INT NUMBER_OF_IMAGES = 2;
AIL_CONST_TEXT_PTR IMAGE_LIST[NUMBER_OF_IMAGES] =
   {
   EXAMPLE_OCR_PATH AIL_TEXT("SemiOcr1.mim"),
   EXAMPLE_OCR_PATH AIL_TEXT("SemiOcr2.mim")
   };

AIL_CONST_TEXT_PTR CONTEXT_PATH = EXAMPLE_OCR_PATH AIL_TEXT("SEMI_M12-92_01.mfo");

//****************************************************************************
// Example description.
//****************************************************************************
void PrintHeader()   
   {
   MosPrintf(AIL_TEXT("[EXAMPLE NAME]\n"));
   MosPrintf(AIL_TEXT("SemiOcr\n\n"));

   MosPrintf(AIL_TEXT("[SYNOPSIS]\n"));
   MosPrintf(AIL_TEXT("This example performs an automatic background subtraction using morphological\n"));
   MosPrintf(AIL_TEXT("operations before reading a string composed of SEMI fonts.\n\n"));

   MosPrintf(AIL_TEXT("[MODULES USED]\n"));
   MosPrintf(AIL_TEXT("Modules used: application, system, display, buffer, graphic, \n"));
   MosPrintf(AIL_TEXT("image processing, OCR.\n\n"));
   }

//*****************************************************************************
// Main.
//*****************************************************************************
int MosMain(void)
   {
   AIL_ID     AilApplication = M_NULL,   // Application identifier.
              AilSystem      = M_NULL,   // System identifier.
              AilDisplay     = M_NULL,   // Display identifier.
              AilGraphicList = M_NULL,   // Graphic List buffer identifier.
              AilOcrContext  = M_NULL,   // OCR context identifier.
              AilStructElem  = M_NULL,   // Structuring element buffer identifier.
              AilOcrResult   = M_NULL,   // OCR result buffer identifier.
              AilImage       = M_NULL,   // Image buffer identifier.
              AilTmp8Image   = M_NULL,   // Image buffer identifier.
              AilTmp16Image  = M_NULL;   // Image buffer identifier.
   AIL_INT    NumStringRead = 0;         // Number of string read.
   AIL_DOUBLE PositionX[NB_CHAR],        // Position of the characters read.
              PositionY[NB_CHAR];        // Position of the characters read. 
   AIL_TEXT_CHAR  ResultString[NB_CHAR]; // Array of characters to read.

   // Print Header. 
   PrintHeader();
   MosPrintf(AIL_TEXT("Press any key to continue.\n\n"));
   MosGetch();

   // Allocate objects.
   MappAlloc(AIL_TEXT("M_DEFAULT"), M_DEFAULT, &AilApplication);
   MsysAlloc(M_DEFAULT, M_SYSTEM_HOST, M_DEFAULT, M_DEFAULT, &AilSystem);
   MdispAlloc(AilSystem, M_DEFAULT, AIL_TEXT("M_DEFAULT"), M_WINDOWED, &AilDisplay);
   MgraAllocList(AilSystem, M_DEFAULT, &AilGraphicList);
   MdispControl(AilDisplay, M_ASSOCIATED_GRAPHIC_LIST_ID, AilGraphicList);

   // Allocate a linear structuring element and set its elements to 0.
   MbufAlloc1d(AilSystem, 7, 32 + M_UNSIGNED, M_STRUCT_ELEMENT, &AilStructElem);
   MbufClear(AilStructElem, 0);

   // Restore the OCR context.
   MocrRestoreFont(CONTEXT_PATH, M_RESTORE, AilSystem, &AilOcrContext);
   MocrPreprocess(AilOcrContext, M_DEFAULT);

   // Allocate an OCR result buffer.
   MocrAllocResult(AilSystem, M_DEFAULT, &AilOcrResult);

   for (AIL_INT ImageIndex = 0; ImageIndex < NUMBER_OF_IMAGES; ImageIndex++)
      {
      // Clear the graphic list.
      MgraClear(M_DEFAULT, AilGraphicList);

      // Restore the buffer.
      AIL_INT SizeX = MbufDiskInquire(IMAGE_LIST[ImageIndex], M_SIZE_X, M_NULL);
      AIL_INT SizeY = MbufDiskInquire(IMAGE_LIST[ImageIndex], M_SIZE_Y, M_NULL);

      MbufAlloc2d(AilSystem, SizeX, SizeY, 8 + M_UNSIGNED, M_IMAGE + M_PROC + M_DISP, &AilImage);
      MbufLoad(IMAGE_LIST[ImageIndex], AilImage);

      // Allocate temporary buffers.
      MbufAlloc2d(AilSystem, SizeX, SizeY, 8 + M_UNSIGNED, M_IMAGE + M_PROC + M_DISP, &AilTmp8Image);
      MbufAlloc2d(AilSystem, SizeX, SizeY, 16 + M_UNSIGNED, M_IMAGE + M_PROC + M_DISP, &AilTmp16Image);

      MdispSelect(AilDisplay, AilImage);
      MosPrintf(AIL_TEXT("A new image is loaded.\nPress any key to continue.\n\n"));
      MosGetch();

      // Create an estimate of the background.
      MimMorphic(AilImage, AilTmp8Image, AilStructElem, M_CLOSE, NUMBER_OF_CLOSE_ITERATIONS, M_GRAYSCALE);

      MdispSelect(AilDisplay, AilTmp8Image);
      MosPrintf(AIL_TEXT("The background estimation is displayed.\nPress any key to continue.\n\n"));
      MosGetch();

      // Divide the source image by the background image.
      MimArith(AilImage, 255, AilTmp16Image, M_MULT_CONST);
      MimArith(AilTmp16Image, AilTmp8Image, AilTmp8Image, M_DIV);

      // Read the string in the preprocessed image.
      MocrReadString(AilTmp8Image, AilOcrContext, AilOcrResult);
      MocrGetResult(AilOcrResult, M_NB_STRING + M_TYPE_AIL_INT, &NumStringRead);

      if (NumStringRead == 1)
         {
         AIL_INT StringSize = 0;

         MocrGetResult(AilOcrResult, M_STRING, ResultString);
         MocrGetResult(AilOcrResult, M_CHAR_POSITION_X, PositionX);
         MocrGetResult(AilOcrResult, M_CHAR_POSITION_Y, PositionY);

         // Print the results in the console.
         MosPrintf(AIL_TEXT("The background estimation is subtracted from the\n"));
         MosPrintf(AIL_TEXT("original image. The OCR operation is then performed.\n"));
         MosPrintf(AIL_TEXT("The string read is: \"%s\".\n\n"), ResultString);

         MgraControl(M_DEFAULT, M_COLOR, M_COLOR_BLUE);
         MocrDraw(M_DEFAULT, AilOcrResult, AilGraphicList, M_DRAW_STRING_CHAR_BOX, M_DEFAULT, M_NULL, M_DEFAULT);
         MocrDraw(M_DEFAULT, AilOcrResult, AilGraphicList, M_DRAW_STRING_CHAR_POSITION, M_DEFAULT, M_NULL, M_DEFAULT);

         MgraControl(M_DEFAULT, M_COLOR, M_COLOR_GREEN);
         MgraFont(M_DEFAULT, M_FONT_DEFAULT_MEDIUM);
         MgraText(M_DEFAULT, AilGraphicList, PositionX[0], PositionY[0] + 50, ResultString);

         MosPrintf(AIL_TEXT("Press any key to continue.\n\n"));
         MosGetch();
         }

      MbufFree(AilTmp8Image);
      MbufFree(AilTmp16Image);
      MbufFree(AilImage);
      }

   // Release the allocated objects.
   MocrFree(AilOcrResult);
   MocrFree(AilOcrContext);
   MbufFree(AilStructElem);
   MgraFree(AilGraphicList);
   MdispFree(AilDisplay);
   MsysFree(AilSystem);
   MappFree(AilApplication);

   MosPrintf(AIL_TEXT("Press any key to end.\n\n"));
   MosGetch();

   return 0;
   }
