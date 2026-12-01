package structures

import (
	"bufio"
	"encoding/binary"
	"errors"
	"fmt"
	"io"
	"os"
	"strconv"
	"strings"
)

const maxCollectionSize = 10000000

// hashPair хранит пару ключ-значение для сериализации хеш-таблицы
type hashPair struct {
	key   int
	value string
}

// joinValues объединяет элементы в строку вида [a, b]
func joinValues(values []string) string {
	return "[" + strings.Join(values, ", ") + "]"
}

// escapeLine экранирует переводы строк и обратные слеши
func escapeLine(text string) string {
	var out strings.Builder
	for i := 0; i < len(text); i++ {
		switch text[i] {
		case '\\':
			out.WriteString(`\\`)
		case '\n':
			out.WriteString(`\n`)
		case '\r':
			out.WriteString(`\r`)
		default:
			out.WriteByte(text[i])
		}
	}
	return out.String()
}

// unescapeLine восстанавливает строку из текстового представления
func unescapeLine(text string) string {
	var out strings.Builder
	for i := 0; i < len(text); i++ {
		if text[i] == '\\' && i+1 < len(text) {
			switch text[i+1] {
			case 'n':
				out.WriteByte('\n')
				i++
				continue
			case 'r':
				out.WriteByte('\r')
				i++
				continue
			case '\\':
				out.WriteByte('\\')
				i++
				continue
			}
		}
		out.WriteByte(text[i])
	}
	return out.String()
}

// writeBinaryString записывает строку с префиксом длины в бинарный поток
func writeBinaryString(w io.Writer, text string) error {
	length := uint64(len(text))
	if err := binary.Write(w, binary.LittleEndian, length); err != nil {
		return err
	}
	if length > 0 {
		if _, err := io.WriteString(w, text); err != nil {
			return err
		}
	}
	return nil
}

// readBinaryString считывает строку из бинарного потока с проверкой размера
func readBinaryString(r io.Reader) (string, error) {
	var length uint64
	if err := binary.Read(r, binary.LittleEndian, &length); err != nil {
		return "", err
	}
	if length > maxCollectionSize {
		return "", errors.New("некорректная длина строки в файле")
	}
	if length == 0 {
		return "", nil
	}
	buf := make([]byte, length)
	if _, err := io.ReadFull(r, buf); err != nil {
		return "", err
	}
	return string(buf), nil
}

// saveStringsText сохраняет список строк в текстовый файл
func saveStringsText(filename string, items []string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	writer := bufio.NewWriter(file)
	if _, err := fmt.Fprintf(writer, "%d\n", len(items)); err != nil {
		return err
	}
	for _, item := range items {
		if _, err := fmt.Fprintln(writer, escapeLine(item)); err != nil {
			return err
		}
	}
	return writer.Flush()
}

// loadStringsText загружает список строк из текстового файла
func loadStringsText(filename string) ([]string, error) {
	file, err := os.Open(filename)
	if err != nil {
		return nil, err
	}
	defer func() { _ = file.Close() }()

	scanner := bufio.NewScanner(file)
	if !scanner.Scan() {
		return nil, errors.New("пустой текстовый файл")
	}
	count, err := strconv.Atoi(scanner.Text())
	if err != nil || count < 0 || count > maxCollectionSize {
		return nil, errors.New("некорректный заголовок файла")
	}
	items := make([]string, 0, count)
	for i := 0; i < count; i++ {
		if !scanner.Scan() {
			return nil, errors.New("неожиданный конец текстового файла")
		}
		items = append(items, unescapeLine(scanner.Text()))
	}
	if err := scanner.Err(); err != nil {
		return nil, err
	}
	return items, nil
}

// saveStringsBinary сохраняет список строк в бинарный файл
func saveStringsBinary(filename string, items []string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	count := uint64(len(items))
	if err := binary.Write(file, binary.LittleEndian, count); err != nil {
		return err
	}
	for _, item := range items {
		if err := writeBinaryString(file, item); err != nil {
			return err
		}
	}
	return nil
}

// loadStringsBinary загружает список строк из бинарного файла
func loadStringsBinary(filename string) ([]string, error) {
	file, err := os.Open(filename)
	if err != nil {
		return nil, err
	}
	defer func() { _ = file.Close() }()

	var count uint64
	if err := binary.Read(file, binary.LittleEndian, &count); err != nil {
		return nil, err
	}
	if count > maxCollectionSize {
		return nil, errors.New("некорректное число элементов")
	}
	items := make([]string, 0, count)
	for i := uint64(0); i < count; i++ {
		val, err := readBinaryString(file)
		if err != nil {
			return nil, err
		}
		items = append(items, val)
	}
	return items, nil
}

// savePairsText сохраняет пары ключ-значение в текстовый файл
func savePairsText(filename string, capacity int, items []hashPair) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	writer := bufio.NewWriter(file)
	if _, err := fmt.Fprintf(writer, "%d %d\n", capacity, len(items)); err != nil {
		return err
	}
	for _, item := range items {
		if _, err := fmt.Fprintf(writer, "%d %s\n", item.key, escapeLine(item.value)); err != nil {
			return err
		}
	}
	return writer.Flush()
}

// loadPairsText загружает пары ключ-значение из текстового файла
func loadPairsText(filename string) (int, []hashPair, error) {
	file, err := os.Open(filename)
	if err != nil {
		return 0, nil, err
	}
	defer func() { _ = file.Close() }()

	scanner := bufio.NewScanner(file)
	if !scanner.Scan() {
		return 0, nil, errors.New("пустой файл хеш-таблицы")
	}
	parts := strings.Split(scanner.Text(), " ")
	if len(parts) != 2 {
		return 0, nil, errors.New("некорректный заголовок хеш-таблицы")
	}
	capacity, err1 := strconv.Atoi(parts[0])
	count, err2 := strconv.Atoi(parts[1])
	if err1 != nil || err2 != nil || capacity < 2 || capacity > maxCollectionSize || count < 0 || count > capacity {
		return 0, nil, errors.New("недопустимые параметры хеш-таблицы")
	}
	items := make([]hashPair, 0, count)
	for i := 0; i < count; i++ {
		if !scanner.Scan() {
			return 0, nil, errors.New("недостаточно записей в файле")
		}
		line := scanner.Text()
		spaceIdx := strings.IndexByte(line, ' ')
		if spaceIdx == -1 {
			return 0, nil, errors.New("некорректный формат пары")
		}
		key, err := strconv.Atoi(line[:spaceIdx])
		if err != nil {
			return 0, nil, err
		}
		items = append(items, hashPair{key: key, value: unescapeLine(line[spaceIdx+1:])})
	}
	return capacity, items, scanner.Err()
}

// savePairsBinary сохраняет пары ключ-значение в бинарный файл
func savePairsBinary(filename string, capacity int, items []hashPair) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	if err := binary.Write(file, binary.LittleEndian, uint64(capacity)); err != nil {
		return err
	}
	if err := binary.Write(file, binary.LittleEndian, uint64(len(items))); err != nil {
		return err
	}
	for _, item := range items {
		if err := binary.Write(file, binary.LittleEndian, int32(item.key)); err != nil {
			return err
		}
		if err := writeBinaryString(file, item.value); err != nil {
			return err
		}
	}
	return nil
}

// loadPairsBinary загружает пары ключ-значение из бинарного файла
func loadPairsBinary(filename string) (int, []hashPair, error) {
	file, err := os.Open(filename)
	if err != nil {
		return 0, nil, err
	}
	defer func() { _ = file.Close() }()

	var capacity uint64
	var count uint64
	if err := binary.Read(file, binary.LittleEndian, &capacity); err != nil {
		return 0, nil, err
	}
	if err := binary.Read(file, binary.LittleEndian, &count); err != nil {
		return 0, nil, err
	}
	if capacity < 2 || capacity > maxCollectionSize || count > capacity {
		return 0, nil, errors.New("некорректные параметры бинарной хеш-таблицы")
	}
	items := make([]hashPair, 0, count)
	for i := uint64(0); i < count; i++ {
		var key int32
		if err := binary.Read(file, binary.LittleEndian, &key); err != nil {
			return 0, nil, err
		}
		val, err := readBinaryString(file)
		if err != nil {
			return 0, nil, err
		}
		items = append(items, hashPair{key: int(key), value: val})
	}
	return int(capacity), items, nil
}
