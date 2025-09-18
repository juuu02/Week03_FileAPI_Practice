#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <locale.h>

void PrintFileAttributes(DWORD attributes) {
    wprintf(L"File attributes: ");

    if (attributes & FILE_ATTRIBUTE_DIRECTORY)
        wprintf(L"Directory ");
    if (attributes & FILE_ATTRIBUTE_READONLY)
        wprintf(L"ReadOnly ");
    if (attributes & FILE_ATTRIBUTE_HIDDEN)
        wprintf(L"Hidden ");
    if (attributes & FILE_ATTRIBUTE_SYSTEM)
        wprintf(L"System ");
    if (attributes & FILE_ATTRIBUTE_ARCHIVE)
        wprintf(L"Archive ");
    if (attributes == FILE_ATTRIBUTE_NORMAL)
        wprintf(L"Normal ");

    wprintf(L"\n");
}

void PrintFileTime(FILETIME *pFileTime, const wchar_t *label) {
    SYSTEMTIME systemTime;

    // TODO 1: FileTimeToSystemTime을 사용하여 FILETIME을 SYSTEMTIME으로 변환
    // 힌트: FileTimeToSystemTime(pFileTime, &systemTime)
    /* 여기에 시간 변환과 출력 코드를 작성하세요 */
    if (FileTimeToSystemTime(pFileTime, &systemTime)) {
        wprintf(L"%s: %04d-%02d-%02d %02d:%02d:%02d\n", label,
                systemTime.wYear, systemTime.wMonth, systemTime.wDay,
                systemTime.wHour, systemTime.wMinute, systemTime.wSecond);
    } else {
        wprintf(L"Failed to convert file time: %d\n", GetLastError());
	}
}

int main() {
    setlocale(LC_ALL, "");
    wchar_t fileName[MAX_PATH];
    DWORD attributes;
    HANDLE hFile = NULL;
    DWORD fileSize;
    FILETIME creationTime, lastAccessTime, lastWriteTime;

    wprintf(L"=== Problem 2: File Information Query ===\n\n");

    // 사용자로부터 파일명 입력받기

    
    wprintf(L"Enter file name: ");
    if (wscanf_s(L"%s", fileName, MAX_PATH) != 1) {
        wprintf(L"File name input error\n");
        return 1;
    }

    // TODO 2: GetFileAttributes로 파일 속성 확인
    // 힌트: attributes = GetFileAttributesW(fileName);
    /* 여기에 파일 속성 확인과 에러 처리를 작성하세요 */

	attributes = GetFileAttributesW(fileName);

    if ((attributes = GetFileAttributesW(fileName)) == INVALID_FILE_ATTRIBUTES) {
        wprintf(L"File does not exist or cannot access: %d\n", GetLastError());
        return 1;
	}

    wprintf(L"\n=== File Information ===\n");
    wprintf(L"File name: %s\n", fileName);

    // 파일 속성 출력
    PrintFileAttributes(attributes);

    // 디렉토리가 아닌 경우에만 파일 크기와 시간 정보 조회
    if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        // TODO 3: CreateFile로 파일 열기 (읽기 권한으로)
        // 힌트: GENERIC_READ, OPEN_EXISTING 사용
        hFile = CreateFileW(
            fileName,
            GENERIC_READ,
            FILE_SHARE_READ,
            NULL,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            NULL
        );

        if (hFile == INVALID_HANDLE_VALUE) {
            wprintf(L"Failed to open file: %d\n", GetLastError());
            return 1;
        }
    }

        // TODO 4: GetFileSize로 파일 크기 확인
        // 힌트: fileSize = GetFileSize(hFile, NULL);
        /* 여기에 파일 크기 확인과 출력을 작성하세요 */

		fileSize = GetFileSize(hFile, NULL);
		if (fileSize == INVALID_FILE_SIZE && GetLastError() != NO_ERROR) {
            wprintf(L"Failed to get file size: %d\n", GetLastError());
            CloseHandle(hFile);
            return 1;
		}
		wprintf(L"File size: %u bytes\n", fileSize);

        // TODO 5: GetFileTime으로 파일 시간 정보 확인
        // 힌트: GetFileTime(hFile, &creationTime, &lastAccessTime, &lastWriteTime)
        /* 여기에 파일 시간 정보 확인과 출력을 작성하세요 */

		if (GetFileTime(hFile, &creationTime, &lastAccessTime, &lastWriteTime)) {
			PrintFileTime(&creationTime, L"Creation Time");
			PrintFileTime(&lastAccessTime, L"Last Access Time");
			PrintFileTime(&lastWriteTime, L"Last Write Time");

        CloseHandle(hFile);
        } else {
            wprintf(L"This is a directory. Size and time info are not displayed.\n");
        }
        return 0;
}

/*
 * 실습 과제:
 * 1. 위 코드의 TODO 부분을 완성하세요
 * 2. 존재하는 파일과 존재하지 않는 파일로 테스트해보세요
 * 3. 디렉토리 이름을 입력해서 동작을 확인해보세요
 * 4. 시스템 파일(예: C:\Windows\system32\kernel32.dll)로 테스트해보세요
 *
 * 추가 도전:
 * - 파일 크기를 KB, MB 단위로 표시하는 기능 추가
 * - 64비트 파일 크기 지원 (GetFileSizeEx 사용)
 * - 파일 속성을 변경하는 기능 추가 (SetFileAttributes)
 */