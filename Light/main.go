package main

import (
	"cmp"
	"log"
	"math"
	"os"
	"slices"
	"strconv"
	"strings"
)

const inputFilePath = "input.txt"

type CountNumber struct {
	Number int
	Count  int
}

func main() {
	input := LoadInput()
	if len(input) == 0 || input == nil {
		log.Fatalln("input is empty, exitting...")
	}
	slices.Sort(input)

	MostCommon(input)
	LeastCommon(input)
}

func LeastCommon(input []int) int {
	var threeLeastCommon [3]CountNumber
	for i := range threeLeastCommon {
		threeLeastCommon[i] = CountNumber{
			Number: 1,
			Count:  math.MaxInt,
		}
	}
	var prev CountNumber = CountNumber{
		Number: input[0],
		Count:  0,
	}
	for _, n := range input {
		if n == prev.Number {
			prev.Count++
		} else {
			for i, cn := range threeLeastCommon {
				if cn.Count > prev.Count {
					threeLeastCommon[i] = prev
					slices.SortFunc(threeLeastCommon[:], func(a, b CountNumber) int {
						return cmp.Compare(b.Count, a.Count)
					})
					break
				}
			}
			prev.Count = 1
			prev.Number = n
		}
	}

	for i, cn := range threeLeastCommon {
		if cn.Count > prev.Count {
			threeLeastCommon[i] = prev
			slices.SortFunc(threeLeastCommon[:], func(a, b CountNumber) int {
				return cmp.Compare(b.Count, a.Count)
			})
			break
		}
	}

	log.Println("Three Least Common Numbers: ")
	log.Print(threeLeastCommon)
	result := 1
	for _, n := range threeLeastCommon {
		result *= n.Number
	}
	log.Println("The Result: ")
	log.Print(result)
	return result
}

func MostCommon(input []int) int {
	var threeMostCommon [3]CountNumber
	var prev CountNumber = CountNumber{
		Number: input[0],
		Count:  0,
	}
	for _, n := range input {
		if n == prev.Number {
			prev.Count++
		} else {
			for i, cn := range threeMostCommon {
				if cn.Count < prev.Count {
					threeMostCommon[i] = prev
					slices.SortFunc(threeMostCommon[:], func(a, b CountNumber) int {
						return cmp.Compare(a.Count, b.Count)
					})
					break
				}
			}
			prev.Count = 1
			prev.Number = n
		}
	}

	for i, cn := range threeMostCommon {
		if cn.Count < prev.Count {
			threeMostCommon[i] = prev
			slices.SortFunc(threeMostCommon[:], func(a, b CountNumber) int {
				return cmp.Compare(a.Count, b.Count)
			})
			break
		}
	}

	log.Println("Three Most Common Numbers: ")
	log.Print(threeMostCommon)
	result := 1
	for _, n := range threeMostCommon {
		result *= n.Number
	}
	log.Println("The Result: ")
	log.Print(result)
	return result
}

func LoadInput() []int {
	fileByteContent, err := os.ReadFile(inputFilePath)
	if err != nil {
		log.Fatalln("File not found, exitting...")
	}
	fileContent := strings.Split(string(fileByteContent), "\n")
	fileContent = fileContent[:len(fileContent)-1]
	input := make([]int, len(fileContent))
	for i, item := range fileContent {
		value, err := strconv.Atoi(item)
		if err != nil {
			log.Fatalln("Non-numeric data in input file, exitting...")
		}
		input[i] = value
	}
	return input
}
