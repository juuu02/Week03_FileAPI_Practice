/*
 * 문제 5: 디렉토리 관리자
 *
 * 요구사항:
 * 1. 새 디렉토리 생성
 * 2. 디렉토리 삭제 (비어있는 경우만)
 * 3. 디렉토리 전체 크기 계산 (재귀적)
 * 4. 디렉토리 트리 구조 출력
 *
 * 학습 목표:
 * - CreateDirectory/RemoveDirectory 함수 사용법
 * - 재귀적 디렉토리 탐색
 * - 디렉토리 크기 계산
 * - 메뉴 기반 사용자 인터페이스
 */

#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <locale.h>

// 전역 변수로 통계 정보 관리
typedef struct {
    int fileCount;
    int dirCount;
    __int64 totalSize;
} DirectoryStats;

void PrintDirectoryTree(const wchar_t* path, int depth, DirectoryStats* stats) {
    WIN32_FIND_DATAW findData;
    HANDLE hFind;
    wchar_t searchPath[MAX_PATH];
    wchar_t fullPath[MAX_PATH];

    // TODO 1: 검색 패턴 생성 (path\*)
    // 힌트: swprintf_s(searchPath, MAX_PATH, L"%s\\*", path);
    /* 여기에 검색 패턴 생성 코드를 작성하세요 */

    hFind = FindFirstFileW(searchPath, &findData);
    if (hFind == INVALID_HANDLE_VALUE) {
        return;
    }

    do {
        // "."과 ".." 제외
        if (wcscmp(findData.cFileName, L".") == 0 ||
            wcscmp(findData.cFileName, L"..") == 0) {
            continue;
        }

        // 들여쓰기 출력
        for (int i = 0; i < depth; i++) {
            wprintf(L"  ");
        }

        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            // TODO 2: 디렉토리 출력 및 재귀 호출
            // 힌트: [DIR] 표시, stats->dirCount 증가, 재귀 호출
            /* 여기에 디렉토리 처리 코드를 작성하세요 */
        } else {
            // TODO 3: 파일 정보 출력
            // 힌트: [FILE] 표시, 파일 크기 계산, stats 업데이트
            /* 여기에 파일 처리 코드를 작성하세요 */
        }

    } while (FindNextFileW(hFind, &findData));

    FindClose(hFind);
}

__int64 CalculateDirectorySize(const wchar_t* path) {
    WIN32_FIND_DATAW findData;
    HANDLE hFind;
    wchar_t searchPath[MAX_PATH];
    wchar_t fullPath[MAX_PATH];
    __int64 totalSize = 0;

    swprintf_s(searchPath, MAX_PATH, L"%s\\*", path);

    hFind = FindFirstFileW(searchPath, &findData);
    if (hFind == INVALID_HANDLE_VALUE) {
        return 0;
    }

    do {
        if (wcscmp(findData.cFileName, L".") == 0 ||
            wcscmp(findData.cFileName, L"..") == 0) {
            continue;
        }

        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            // TODO 4: 하위 디렉토리 크기 재귀 계산
            // 힌트: CalculateDirectorySize 재귀 호출
            /* 여기에 재귀 계산 코드를 작성하세요 */
        } else {
            // TODO 5: 파일 크기 누적
            // 힌트: nFileSizeHigh와 nFileSizeLow로 64비트 크기 계산
            /* 여기에 파일 크기 누적 코드를 작성하세요 */
        }

    } while (FindNextFileW(hFind, &findData));

    FindClose(hFind);
    return totalSize;
}

BOOL IsDirectoryEmpty(const wchar_t* path) {
    WIN32_FIND_DATAW findData;
    HANDLE hFind;
    wchar_t searchPath[MAX_PATH];
    BOOL isEmpty = TRUE;

    swprintf_s(searchPath, MAX_PATH, L"%s\\*", path);

    hFind = FindFirstFileW(searchPath, &findData);
    if (hFind == INVALID_HANDLE_VALUE) {
        return TRUE;  // 접근할 수 없으면 비어있다고 가정
    }

    do {
        if (wcscmp(findData.cFileName, L".") != 0 &&
            wcscmp(findData.cFileName, L"..") != 0) {
            isEmpty = FALSE;
            break;
        }
    } while (FindNextFileW(hFind, &findData));

    FindClose(hFind);
    return isEmpty;
}

void CreateNewDirectory() {
    wchar_t dirPath[MAX_PATH];

    wprintf(L"Enter directory path to create: ");
    if (wscanf_s(L"%s", dirPath, MAX_PATH) != 1) {
        wprintf(L"Path input error\n");
        return;
    }

    // TODO 6: CreateDirectory로 디렉토리 생성
    // 힌트: CreateDirectoryW(dirPath, NULL)
    /* 여기에 디렉토리 생성과 에러 처리를 작성하세요 */
}

void RemoveEmptyDirectory() {
    wchar_t dirPath[MAX_PATH];

    wprintf(L"Enter directory path to remove: ");
    if (wscanf_s(L"%s", dirPath, MAX_PATH) != 1) {
        wprintf(L"Path input error\n");
        return;
    }

    // 디렉토리 존재 확인
    DWORD attributes = GetFileAttributesW(dirPath);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        wprintf(L"Directory does not exist.\n");
        return;
    }

    if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        wprintf(L"The specified path is not a directory.\n");
        return;
    }

    // 디렉토리가 비어있는지 확인
    if (!IsDirectoryEmpty(dirPath)) {
        wprintf(L"Directory is not empty. Please delete contents first.\n");
        return;
    }

    // TODO 7: RemoveDirectory로 디렉토리 삭제
    // 힌트: RemoveDirectoryW(dirPath)
    /* 여기에 디렉토리 삭제와 에러 처리를 작성하세요 */
}

void ShowDirectoryInfo() {
    wchar_t dirPath[MAX_PATH];
    DirectoryStats stats = {0, 0, 0};

    wprintf(L"Enter directory path to show info: ");
    if (wscanf_s(L"%s", dirPath, MAX_PATH) != 1) {
        wprintf(L"Path input error\n");
        return;
    }

    // 디렉토리 존재 확인
    DWORD attributes = GetFileAttributesW(dirPath);
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        wprintf(L"Invalid directory path.\n");
        return;
    }

    wprintf(L"\n=== Directory Info ===\n");
    wprintf(L"Path: %s\n\n", dirPath);

    wprintf(L"Directory tree:\n");
    PrintDirectoryTree(dirPath, 0, &stats);

    wprintf(L"\n=== Statistics ===\n");
    wprintf(L"Total files: %d\n", stats.fileCount);
    wprintf(L"Total directories: %d\n", stats.dirCount);
    wprintf(L"Total size: %lld bytes\n", stats.totalSize);

    if (stats.totalSize > 1024 * 1024 * 1024) {
        wprintf(L"Total size: %.2f GB\n", stats.totalSize / (1024.0 * 1024.0 * 1024.0));
    } else if (stats.totalSize > 1024 * 1024) {
        wprintf(L"Total size: %.2f MB\n", stats.totalSize / (1024.0 * 1024.0));
    } else if (stats.totalSize > 1024) {
        wprintf(L"Total size: %.2f KB\n", stats.totalSize / 1024.0);
    }
}

void ShowMenu() {
    wprintf(L"\n=== Directory Manager ===\n");
    wprintf(L"1. Create directory\n");
    wprintf(L"2. Remove directory (only if empty)\n");
    wprintf(L"3. Show directory info\n");
    wprintf(L"4. Exit\n");
    wprintf(L"Select (1-4): ");
}

int main() {
    setlocale(LC_ALL, "");
    int choice;

    wprintf(L"=== Problem 5: Directory Manager ===\n");

    while (TRUE) {
        ShowMenu();
        if (scanf_s("%d", &choice) != 1) {
            wprintf(L"Invalid input.\n");
            while (getchar() != '\n');  // clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                CreateNewDirectory();
                break;
            case 2:
                RemoveEmptyDirectory();
                break;
            case 3:
                ShowDirectoryInfo();
                break;
            case 4:
                wprintf(L"Exiting program.\n");
                return 0;
            default:
                wprintf(L"Invalid selection. Enter a number between 1 and 4.\n");
        }
    }

    return 0;
}

/*
 * 실습 과제:
 * 1. 위 코드의 TODO 부분을 완성하세요
 * 2. 여러 깊이의 디렉토리 구조를 만들고 테스트해보세요
 * 3. 큰 파일들이 있는 디렉토리로 크기 계산을 테스트해보세요
 * 4. 권한이 없는 디렉토리에 접근할 때의 동작을 확인해보세요
 *
 * 추가 도전:
 * - 디렉토리와 하위 내용을 모두 삭제하는 기능 추가
 * - 디렉토리 이동/이름 변경 기능 추가
 * - 파일 확장자별 통계 기능 추가
 * - 진행률 표시와 함께 대용량 디렉토리 처리 최적화
 */