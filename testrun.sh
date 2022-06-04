#!/bin/bash

if [ -z "$1" ]; then
  echo "please provide an address"
  exit 1
fi

go4analysis -run -disable-asf -no-prefs \
  -step 0 -enable-step -user "$1" \
  -step 1 -disable-step \
  -step 2 -disable-step \
  -step 3 -disable-step

