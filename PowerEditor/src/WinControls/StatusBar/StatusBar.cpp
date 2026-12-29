// This file is part of Notepad++ project
// Copyright (c) 2021 adzm / Adam D. Walling

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// at your option any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "StatusBar.h"

#include <QMouseEvent>

#include "NppMessages.h"

namespace
{
	// A QStatusBar reporting its clicks as the notifications the application logic handles.
	// The labels ignore the mouse, so their events arrive here.
	class PartsStatusBar final : public QStatusBar
	{
	public:
		PartsStatusBar(StatusBar* owner, QWidget* parent) : QStatusBar(parent), _owner(owner) {}

	protected:
		void mousePressEvent(QMouseEvent* event) override
		{
			press(event, false);
		}

		void mouseDoubleClickEvent(QMouseEvent* event) override
		{
			press(event, true);
		}

		// Everything is sent on the release, so that a menu or dialog never opens with a button held
		void mouseReleaseEvent(QMouseEvent* event) override
		{
			const int part = _owner->partAt(event->position().toPoint());
			const bool isClick = part != -1 && part == _pressedPart && event->button() == _pressedButton;
			const bool isDouble = _isDouble;
			_pressedPart = -1;
			_isDouble = false;
			if (!isClick)
				return;

			if (event->button() == Qt::RightButton)
			{
				_owner->notify(NM_RCLICK, part);
				return;
			}
			// As on Win32: the second release of a double click is a click too
			_owner->notify(NM_CLICK, part);
			if (isDouble)
				_owner->notify(NM_DBLCLK, part);
		}

	private:
		StatusBar* _owner;
		int _pressedPart = -1;
		Qt::MouseButton _pressedButton = Qt::NoButton;
		bool _isDouble = false;

		void press(QMouseEvent* event, bool isDouble)
		{
			const bool isHandled = event->button() == Qt::LeftButton || event->button() == Qt::RightButton;
			_pressedPart = isHandled ? _owner->partAt(event->position().toPoint()) : -1;
			_pressedButton = event->button();
			_isDouble = isDouble && event->button() == Qt::LeftButton;
			event->accept();
		}
	};
}

void StatusBar::init(HINSTANCE hInst, HWND hPere, int nbParts)
{
	Window::init(hInst, hPere);

	auto* bar = new PartsStatusBar(this, hPere);
	bar->setSizeGripEnabled(true);
	_hSelf = bar;

	for (int i = 0; i < nbParts; ++i)
	{
		auto* part = new QLabel(bar);
		part->setFrameShape(QFrame::NoFrame);
		part->setTextFormat(Qt::PlainText);
		// The first part takes the free space, as it does in the original with its width of -1
		bar->addPermanentWidget(part, (i == 0) ? 1 : 0);
		_parts.push_back(part);
	}
}

bool StatusBar::setPartWidth(int whichPart, int width)
{
	if (whichPart < 0 || static_cast<size_t>(whichPart) >= _parts.size())
		return false;
	if (width > 0)
		_parts[whichPart]->setMinimumWidth(width);
	return true;
}

void StatusBar::destroy()
{
	delete _hSelf;
	_hSelf = nullptr;
	_parts.clear();
}

int StatusBar::getHeight() const
{
	return (_hSelf && _hSelf->isVisible()) ? _hSelf->height() : 0;
}

bool StatusBar::setText(const wchar_t* str, int whichPart)
{
	if (whichPart < 0 || static_cast<size_t>(whichPart) >= _parts.size())
		return false;
	_parts[whichPart]->setText(QString::fromWCharArray(str));
	return true;
}

int StatusBar::partAt(const QPoint& point) const
{
	for (size_t i = 0; i < _parts.size(); ++i)
	{
		if (_parts[i]->geometry().contains(point))
			return static_cast<int>(i);
	}
	return -1;
}

void StatusBar::notify(UINT notifyCode, int whichPart)
{
	NMMOUSE nmm{};
	nmm.hdr.hwndFrom = _hSelf;
	nmm.hdr.code = notifyCode;
	nmm.hdr.idFrom = reinterpret_cast<UINT_PTR>(this);
	nmm.dwItemSpec = static_cast<DWORD_PTR>(whichPart);
	::SendMessage(_hParent, WM_NOTIFY, 0, reinterpret_cast<LPARAM>(&nmm));
}

bool StatusBar::setOwnerDrawText(const wchar_t* str)
{
	return setText(str, 0);
}
