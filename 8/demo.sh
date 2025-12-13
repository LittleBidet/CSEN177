#!/bin/bash
echo "----------Running Make----------"
make all
echo "----------Listing Files----------"
ls -l file?.txt
echo "----------Running Steps----------"
echo "Step 2"
for file in file1.txt file2.txt file3.txt file4.txt
do
    sudo purge
    gtime -f "step2 $file %e" ./step2 $file
done
sudo purge
echo "Step 3"
for file in file1.txt file2.txt file3.txt file4.txt
do
    for buffer in 100 1000 10000 100000
    do
        sudo purge
        gtime -f "step3 $file $buffer %e" ./step3 $file $buffer
    done
done
echo "Step 4"
for file in file1.txt file2.txt file3.txt file4.txt
do
    for buffer in 100 1000 10000 100000
    do
        sudo purge
        gtime -f "step4 $file $buffer %e" ./step4 $file $buffer
    done
done
echo "Step 5"
for file in file1.txt file2.txt file3.txt file4.txt
do
    for buffer in 100 1000 10000 100000
    do
        for thread in 2 8 32 64
        do
            sudo purge
            gtime -f "step5 $file $buffer $thread %e" ./step5 $file $buffer $thread
        done
    done
done
make clean
