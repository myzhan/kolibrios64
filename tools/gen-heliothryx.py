#!/usr/bin/env python3
"""Build Roman Shuvalov's Heliothryx game core for native x86-64."""
from rs_game import generate

generate('heliothryx', 'heliothryx', 'helio', ('rsgamelogic',))
