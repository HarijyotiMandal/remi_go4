#!/bin/bash
go4analysis -run -disable-asf -no-prefs \
  -step 0 -enable-step -user "test" \
  -step 1 -disable-step \
  -step 2 -disable-step \
  -step 3 -disable-step

