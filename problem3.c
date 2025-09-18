/*
 * 문제 3: 디렉토리 탐색
 *
 * 요구사항:
 * 1. 사용자가 지정한 디렉토리의 모든 파일과 하위 디렉토리 출력
 * 2. 파일과 디렉토리를 구분하여 표시
 * 3. 파일 크기와 수정 시간도 함께 출력
 * 4. 와일드카드 패턴으로 특정 파일만 검색하는 기능
 *
 * 학습 목표:
 * - FindFirstFile/FindNextFile/FindClose 함수 사용법
 * - WIN32_FIND_DATA 구조체 활용
 * - 디렉토리와 파일 구분 방법
 */

#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <locale.h>

void PrintFileTime(FILETIME *pFileTime) {
    SYSTEMTIME systemTime;
    if (FileTimeToSystemTime(pFileTime, &systemTime)) {
        wprintf(L"%04d-%02d-%02d %02d:%02d", systemTime.wYear, systemTime.wMonth, systemTime.wDay, systemTime.wHour, systemTime.wMinute);
    } else {
        wprintf(L"     Time Error     ");
    }
}

void PrintFileSize(__int64 fileSize) {
    if (fileSize < 1024) {
        wprintf(L"%8lld B", fileSize);
    } else if (fileSize < 1024 * 1024) {
        wprintf(L"%8.1f KB", fileSize / 1024.0);
    } else {
        wprintf(L"%8.1f MB", fileSize / (1024.0 * 1024.0));
    }
}

int ListDirectory(const wchar_t* searchPath) {
    WIN32_FIND_DATAW findData;
    HANDLE hFind;
    int fileCount = 0, dirCount = 0;
    __int64 totalSize = 0;

    wprintf(L"\nDirectory contents: %ls\n", searchPath);
    wprintf(L"------------------------------------------------------------------\n");
    wprintf(L"Type      Size        Modified Time        Name\n");
    wprintf(L"------------------------------------------------------------------\n");

    // TODO 1: FindFirstFile/FindNextFile로 디렉토리 탐색
    // 힌트: hFind = FindFirstFileW(searchPath, &findData);
    /* 여기에 디렉토리 탐색 코드를 작성하세요 */

	hFind = FindFirstFileW(searchPath, &findData);
    if (hFind == INVALID_HANDLE_VALUE) {
        wprintf(L"Error: Unable to open directory. Error code: %lu\n", GetLastError());
        return 0;
	}

    // TODO 2: 파일과 디렉토리 구분하여 출력
    /* do-while 루프를 사용하여 파일 목록을 처리하세요 */

    do {
        if (wcscmp(findData.cFileName, L".") == 0 || wcscmp(findData.cFileName, L"..") == 0)
            continue;

        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            wprintf(L"[DIR]       ");
            wprintf(L"             ");
            PrintFileTime(&findData.ftLastWriteTime);
            wprintf(L"  %ls\n", findData.cFileName);
            dirCount++;
        }
        else {
            __int64 fileSize = ((__int64)findData.nFileSizeHigh << 32) + findData.nFileSizeLow;
            wprintf(L"[FILE] ");
            PrintFileSize(fileSize);
            wprintf(L"   ");
            PrintFileTime(&findData.ftLastWriteTime);
            wprintf(L"  %ls\n", findData.cFileName);
            fileCount++;
            totalSize += fileSize;
        }
    } while (FindNextFileW(hFind, &findData));

    // TODO 3: FindClose로 리소스 정리
    /* 여기에 FindClose 호출을 작성하세요 */

	FindClose(hFind);

    wprintf(L"------------------------------------------------------------------\n");
    wprintf(L"Total %d files, %d directories\n", fileCount, dirCount);
    wprintf(L"Total file size: ");
    PrintFileSize(totalSize);
    wprintf(L"\n");
    return fileCount + dirCount;
}

int main() {
    setlocale(LC_ALL, "");
    wchar_t directoryPath[MAX_PATH];
    wchar_t searchPattern[MAX_PATH];
    wchar_t fullSearchPath[MAX_PATH];

    wprintf(L"=== Problem 3: Directory Traversal ===\n\n");
    wprintf(L"Enter directory path to search (e.g., C:\\Temp): ");
    if (wscanf_s(L"%s", directoryPath, MAX_PATH) != 1) {
        wprintf(L"Path input error\n");
        return 1;
    }
    wprintf(L"Enter search pattern (e.g., *.txt, *.*, *): ");
    if (wscanf_s(L"%s", searchPattern, MAX_PATH) != 1) {
        wcscpy_s(searchPattern, MAX_PATH, L"*.*");
    }
    swprintf_s(fullSearchPath, MAX_PATH, L"%s\\%s", directoryPath, searchPattern);
    DWORD attributes = GetFileAttributesW(directoryPath);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        wprintf(L"Directory does not exist.\n");
        return 1;
    }
    if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        wprintf(L"The specified path is not a directory.\n");
        return 1;
    }
    int itemCount = ListDirectory(fullSearchPath);
    if (itemCount == 0) {
        wprintf(L"No files found matching the search pattern.\n");
    }
    return 0;
}

/*
 * 실습 과제:
 * 1. 위 코드의 TODO 부분을 완성하세요
 * 2. 여러 디렉토리(C:\Windows, C:\Users 등)로 테스트해보세요
 * 3. 다양한 검색 패턴(*.exe, *.dll, a*.* 등)을 시도해보세요
 * 4. 존재하지 않는 디렉토리로 테스트해서 에러 처리를 확인하세요
 *
 * 추가 도전:
 * - 재귀적으로 하위 디렉토리까지 탐색하는 기능 추가
 * - 파일을 크기순, 날짜순으로 정렬하는 기능 추가
 * - 숨김 파일, 시스템 파일 등의 속성을 표시하는 기능 추가
 * - 총 파일 개수와 크기를 계산하는 기능 추가
 */