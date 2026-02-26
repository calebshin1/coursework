# minIncome finds the record with the minimum income from the file
# Parameters:	
#   a0 contains address of pointer pair array 
#      this is (0x10040000 in our example) 
#      But your code MUST handle any address value
#   a1:the number of records in the file
# Return value: 
#   a0: pointer to actual location of record stock name in file buffer
#
# Consider whether this is a leaf or nested function
# Consider what registers you may have to save and restore
# What type of register is best to use and why.
# This function must make calls to the input_from_record function.

minIncome:
	#if empty file, return 0 for both a0, a1
	bnez a1, minIncome_fileNotEmpty ###F### minIncome Function
	li a0, 0
	ret

minIncome_fileNotEmpty:	
# ----------Begining of student code for minIncome---------
	mv s5,s1 
	mv s6,s4
	addi sp, sp, -16
	sw s11, 12(sp)
	sw s8, 8(sp)
	sw ra, 4(sp)
	sw s7, 0(sp)
	li t3, 58
	li s7, 0
	li s8, 999999999
	li s11, 0
	toTheTop:
	jal income_from_record
	blt a0, s8, lessThan
	j nxt
	lessThan: 
		mv s8, a0
		mv s11, s6
	nxt:
	addi s5,s5,-1 
	addi s6,s6,8
	bgtz s5, toTheTop
	addi a0, s11, -4
	lw s11, 12(sp)
	lw s8, 8(sp)
	lw ra, 4(sp)
	lw s7, 0(sp)
	addi sp, sp, 16
#---------- End student code here for minIncome!------------
	ret

