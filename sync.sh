#!/bin/bash
git add .
git commit -m "Sync automatico: $(date +'%d-%m-%Y %H:%M')"
git push origin main
