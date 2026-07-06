// Menu.cpp
//

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <ddraw.h>
#include "def.h"
#include "resource.h"
#include "pixmap.h"
#include "sound.h"
#include "decor.h"
#include "button.h"
#include "menu.h"
#include "text.h"
#include "misc.h"


/////////////////////////////////////////////////////////////////////////////


#define MARGMENU	0

/////////////////////////////////////////////////////////////////////////////

// Constructeur.

CMenu::CMenu()
{
	m_nbButtons = 0;
	m_selRank = -1;
}

// Destructeur.

CMenu::~CMenu()
{
}

// Détruit le menu.

void CMenu::Delete()
{
	m_nbButtons = 0;
	m_selRank = -1;
}

// Traitement d'un événement.

BOOL CMenu::TreatEvent(UINT message, WPARAM wParam, LPARAM lParam)
{
	POINT        pos;

	if ( m_nbButtons == 0 ) return FALSE;

	pos = ConvLongToPos(lParam);

	switch( message )
	{
		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN:
			if ( MouseDown(pos) ) return TRUE;
			break;

		case WM_MOUSEMOVE:
			if ( MouseMove(pos) ) return TRUE;
			break;
		case WM_LBUTTONUP:
		case WM_RBUTTONUP:
			if ( MouseUp(pos) ) return TRUE;
			break;
	}

	return FALSE;
}

// Détecte dans quel bouton est la souris.

int CMenu::Detect(POINT pos)
{
	int     rank;

	if ( pos.x < m_pos.x || pos.x > m_pos.x+m_dim.x ||
		 pos.y < m_pos.y || pos.y > m_pos.y+m_dim.y ) return -1;

	rank  =  (pos.y-m_pos.y)/(DIMBUTTONY+MARGMENU);
	rank += ((pos.x-m_pos.x)/(DIMBUTTONX+MARGMENU))*m_nbCel.y;

	if ( rank >= m_nbButtons ) return -1;
	return rank;
}

// Bouton de la souris pressé.

BOOL CMenu::MouseDown(POINT pos)
{
	return FALSE;
}

// Souris déplacés.

BOOL CMenu::MouseMove(POINT pos)
{
	m_mousePos = pos;
	m_selRank = Detect(pos);

	if ( pos.x < m_pos.x-(DIMBUTTONX+MARGMENU) ||
		 pos.x > m_pos.x+m_dim.x+(DIMBUTTONX+MARGMENU) ||
		 pos.y < m_pos.y-(DIMBUTTONY+MARGMENU) ||
		 pos.y > m_pos.y+m_dim.y+(DIMBUTTONY+MARGMENU) )
	{
		Delete();  // enlève le menu si souris trop loin !
	}

	return FALSE;
}

// Bouton de la souris relâché.

BOOL CMenu::MouseUp(POINT pos)
{
	m_mousePos = pos;
	m_selRank = Detect(pos);

	return FALSE;
}

// Envoie le message.

void CMenu::Message()
{
	if ( m_selRank != -1 )
	{
		PostMessage(m_hWnd, WM_BUTTON0+m_selRank, 0, 0);
	}
}
