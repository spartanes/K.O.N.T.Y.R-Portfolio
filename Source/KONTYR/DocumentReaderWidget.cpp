// Fill out your copyright notice in the Description page of Project Settings.


#include "DocumentReaderWidget.h"
#include "Components/TextBlock.h"

void UDocumentReaderWidget::SetDocument(FDocumentsData InDocument)
{
	CurrentDocument = InDocument;
	UE_LOG(LogTemp, Log, TEXT("Number pages %d"), GetTheNumberOfPages());
	CurrentPage = 0;
	//Tittle
	if (TitleText != nullptr) 
	{
		TitleText->SetText(CurrentDocument.Title);
	}
	//Pages
	if (PageText != nullptr) 
	{
		if (CurrentDocument.Pages.IsValidIndex(CurrentPage)) 
		{
			PageText->SetText(CurrentDocument.Pages[CurrentPage]);
		}
	}
}
//get the number of pages
int32 UDocumentReaderWidget::GetTheNumberOfPages()
{
	return CurrentDocument.Pages.Num();
}

//flipping through pages

void UDocumentReaderWidget::NextPage() 
{
	if (CurrentDocument.Pages.IsValidIndex(CurrentPage + 1))
	{
		CurrentPage++;

		if (PageText != nullptr)
		{
			PageText->SetText(CurrentDocument.Pages[CurrentPage]);
		}
	}
}

//previous page

void UDocumentReaderWidget::PreviousPage() 
{
	if (CurrentDocument.Pages.IsValidIndex(CurrentPage - 1)) 
	{
		CurrentPage--;
		if (PageText != nullptr) 
		{
			PageText->SetText(CurrentDocument.Pages[CurrentPage]);
		}
	}
}