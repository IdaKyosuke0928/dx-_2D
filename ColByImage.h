#pragma once

class Node;

class ColByImage
{
private:
	const char* RootPath = "Resource/";	// ƒpƒX‚ÌÈ—ª—p

public:
	static void MakeCol(const char* path,  Node* const node);	// ‰æ‘œ‚©‚ç“–‚½‚è”»’è‚ğì¬‚·‚é

};