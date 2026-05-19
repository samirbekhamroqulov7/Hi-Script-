# -*- coding: utf-8 -*-
"""Generator for lessons_python.xml - 21 chapters x 100 lessons = 2100 lessons"""
import os
import xml.sax.saxutils as saxutils

OUTPUT_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "Debug", "Content", "lessons_python.xml")
os.makedirs(os.path.dirname(OUTPUT_PATH), exist_ok=True)

YOUTUBE_IDS = ["_uQrJ0TkZlc", "rfscVS0vtbw", "kqtD5dpn9C8", "eWRfhZUzrAc", "HGOBQPFzWKo", "8DvywoWv6fI"]
