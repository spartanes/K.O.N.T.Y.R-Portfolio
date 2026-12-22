// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Documents.h"
#include "DocumentReaderWidget.generated.h"


class UTextBlock;

UCLASS()
class KONTYR_API UDocumentReaderWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	//Documents UMG
	UPROPERTY(BlueprintReadOnly, Category = "Documents")
	FDocumentsData CurrentDocument;
	UPROPERTY(BlueprintReadOnly, Category = "Documents")
	int32 CurrentPage{ 0 };
	//связать TitleText из WBP с полем в DocumentReaderWidget.h
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TitleText = nullptr;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* PageText = nullptr;
	
public:
	UFUNCTION(BlueprintCallable, Category = "Documents")
	void SetDocument(FDocumentsData InDocument);
	//get the number of pages
	UFUNCTION(BlueprintCallable, Category = "Documents")
	int32 GetTheNumberOfPages();
	//flipping through pages
	UFUNCTION(BlueprintCallable, Category = "Documents")
	void NextPage();
	//previous page
	UFUNCTION(BlueprintCallable, Category= "Documents")
	void PreviousPage();
};
