#!/bin/sh

cd 
cd mojitos/

echo "\n# SHOULD NOT WORK"
echo "===== Infiniband -i"
./bin/mojitos -t 4 -f 1 -i

echo "\n===== Network -d enp0s25"
./bin/mojitos -t 4 -f 1 -d enp0s25

echo "\n===== Funny performance counter -p abcd"
./bin/mojitos -t 4 -f 1 -p abcd

echo "\n===== Funny performance counter -p cpu_cycles,abcd"
./bin/mojitos -t 4 -f 1 -p cpu_cycles,abcd

echo "\n===== Funny flag -abcd"
./bin/mojitos -t 4 -f 1 -abcd

echo "\n===== Funny flag --abcd"
./bin/mojitos -t 4 -f 1 --abcd


echo "\n# SHOULD WORK"
echo "===== Performance counter -p cpu_cycles"
./bin/mojitos -t 4 -f 1 -p cpu_cycles

echo "\n===== Performance counters -p cpu_cycles,cache_ll_r_a,page_faults"
./bin/mojitos -t 4 -f 1 -p cpu_cycles,cache_ll_r_a,page_faults

