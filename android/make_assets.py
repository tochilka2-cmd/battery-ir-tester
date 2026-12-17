#!/usr/bin/env python3
"""Копирует web/index.html в android/assets/ (страница приложения = страница платы)."""
from pathlib import Path
import shutil

here = Path(__file__).resolve().parent
(here / "assets").mkdir(exist_ok=True)
shutil.copyfile(here.parent / "web" / "index.html", here / "assets" / "index.html")
print("assets/index.html обновлён")
