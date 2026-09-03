#!/bin/sh

cd 
cd mojitos/

echo "\n# SHOULD NOT WORK"
echo "===== Infiniband -i"  # ok
./bin/mojitos -t 4 -f 1 -i     

echo "\n===== Network -d enp0s25"  # ok
./bin/mojitos -t 4 -f 1 -d enp0s25    

echo "\n===== Funny performance counter -p abcd"   # ok
./bin/mojitos -t 4 -f 1 -p abcd 

echo "\n===== Funny performance counter -p cpu_cycles,abcd" # ok
./bin/mojitos -t 4 -f 1 -p cpu_cycles,abcd   

echo "\n===== Funny flag -b" # ok
./bin/mojitos -t 4 -f 1 -b

echo "\n===== Funny flag --abcd" # ok
./bin/mojitos -t 4 -f 1 --abcd


echo "\n# SHOULD WORK"
echo "===== Build disk -a" # ok
./bin/mojitos -a -f 4 -t 1

echo "===== Build load -u" # ok
./bin/mojitos -u -f 4 -t 1

echo "===== Build network -d X" # ok
./bin/mojitos -d X -f 4 -t 1

echo "\n===== Performance counters -p cpu_cycles,cache_ll_r_a,page_faults" # ne marche pas :sob:
./bin/mojitos -t 4 -f 1 -p cpu_cycles,cache_ll_r_a,page_faults


