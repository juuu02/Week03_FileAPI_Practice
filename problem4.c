/*
 * 문제 4: 파일 복사기
 *
 * 요구사항:
 * 1. 원본 파일을 대상 파일로 안전하게 복사
 * 2. 복사 진행률을 표시
 * 3. 복사 중 에러 발생 시 적절한 처리
 * 4. 대상 파일이 이미 존재할 때 덮어쓸지 확인
 *
 * 학습 목표:
 * - 대용량 파일을 효율적으로 처리하는 방법
 * - 버퍼를 사용한 파일 I/O
 * - 진행률 표시와 사용자 인터페이스
 * - 에러 처리와 리소스 관리
 */

#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <locale.h>

#define BUFFER_SIZE (64 * 1024)  // 64KB buffer

void PrintProgress(__int64 copied, __int64 total) {
    int percent = (int)((copied * 100) / total);
    int bars = percent / 2;  // 50 bars

    wprintf(L"\rProgress: [");
    for (int i = 0; i < 50; i++) {
        if (i < bars) {
            wprintf(L"=");
        } else if (i == bars) {
            wprintf(L">");
        } else {
            wprintf(L" ");
        }
    }
    wprintf(L"] %d%% (%lld/%lld bytes)", percent, copied, total);
    fflush(stdout);
}

BOOL CopyFileWithProgress(const wchar_t* srcPath, const wchar_t* dstPath) {
    HANDLE hSrc = INVALID_HANDLE_VALUE, hDst = INVALID_HANDLE_VALUE;
    BYTE* buffer = NULL;
    BOOL success = FALSE;
    DWORD bytesRead, bytesWritten;
    __int64 totalSize, copiedSize = 0;

    // TODO 1: 메모리 버퍼 할당
    // 힌트: buffer = (BYTE*)malloc(BUFFER_SIZE);
    /* 여기에 버퍼 할당과 에러 처리를 작성하세요 */
	buffer = (BYTE*)malloc(BUFFER_SIZE);
	if (buffer == NULL) {
		wprintf(L"Memory allocation failed\n");
		goto cleanup;
	}
	// Initialize totalSize
	totalSize = 0;


    // TODO 2: 원본 파일 열기
    // 힌트: GENERIC_READ, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN 사용
    /* 여기에 CreateFileW 함수 호출을 작성하세요 */
	hSrc = CreateFileW(srcPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);


    if (hSrc == INVALID_HANDLE_VALUE) {
        wprintf(L"Failed to open source file: %d\n", GetLastError());
        goto cleanup;
    }

    // TODO 3: 원본 파일 크기 확인
    // 힌트: GetFileSize(hSrc, &fileSizeHigh)를 사용하여 64비트 크기 얻기
    /* 여기에 파일 크기 확인 코드를 작성하세요 */
	DWORD fileSizeLow;
	DWORD fileSizeHigh;
	fileSizeLow = GetFileSize(hSrc, &fileSizeHigh);
	if (fileSizeLow == INVALID_FILE_SIZE && GetLastError() != NO_ERROR) {
		wprintf(L"Failed to get file size: %d\n", GetLastError());
		goto cleanup;
	}
	totalSize = ((__int64)fileSizeHigh << 32) | fileSizeLow;

    wprintf(L"Source file size: %lld bytes\n", totalSize);

    // TODO 4: 대상 파일 생성
    // 힌트: GENERIC_WRITE, CREATE_NEW 사용
    /* 여기에 CreateFileW 함수 호출을 작성하세요 */
	hDst = CreateFileW(dstPath, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);


    if (hDst == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_EXISTS) {
            wprintf(L"Destination file already exists.\n");
        } else {
            wprintf(L"Failed to create destination file: %d\n", error);
        }
        goto cleanup;
    }

    wprintf(L"Copying started...\n");

    // TODO 5: 버퍼를 사용한 파일 복사
    // 힌트: while 루프에서 ReadFile과 WriteFile을 반복하여 복사
    /* 여기에 파일 복사 루프를 작성하세요 */
    /* PrintProgress(copiedSize, totalSize); 를 사용하여 진행률 표시 */
    while (ReadFile(hSrc, buffer, BUFFER_SIZE, &bytesRead, NULL) && bytesRead > 0) {
        if (!WriteFile(hDst, buffer, bytesRead, &bytesWritten, NULL) || bytesRead != bytesWritten) {
            wprintf(L"\nFailed to write to destination file: %d\n", GetLastError());
            goto cleanup;
        }
        copiedSize += bytesWritten;
        PrintProgress(copiedSize, totalSize);
	}


    wprintf(L"\nCopy completed!\n");
    success = TRUE;

cleanup:
    // TODO 6: 리소스 정리
    // 힌트: buffer, hSrc, hDst를 모두 정리해야 함
    /* 여기에 리소스 정리 코드를 작성하세요 */
    if (buffer) {
        free(buffer);
	}
    if (hSrc != INVALID_HANDLE_VALUE) {
		CloseHandle(hSrc);
	}
	if (hDst != INVALID_HANDLE_VALUE) {
		CloseHandle(hDst);
	}


    // Delete partial file if copy failed
    if (!success && hDst != INVALID_HANDLE_VALUE) {
        DeleteFileW(dstPath);
    }


    return success;
}

int main() {
    setlocale(LC_ALL, "");
    wchar_t srcPath[MAX_PATH], dstPath[MAX_PATH];
    wchar_t answer[10];

    wprintf(L"=== Problem 4: File Copier ===\n\n");

    // 원본 파일 경로 입력
    wprintf(L"Enter source file path: ");
    if (wscanf_s(L"%s", srcPath, MAX_PATH) != 1) {
        wprintf(L"File path input error\n");
        return 1;
    }

    // 대상 파일 경로 입력
    wprintf(L"Enter destination file path: ");
    if (wscanf_s(L"%s", dstPath, MAX_PATH) != 1) {
        wprintf(L"File path input error\n");
        return 1;
    }

    // 원본 파일 존재 확인
    DWORD attributes = GetFileAttributesW(srcPath);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        wprintf(L"Source file does not exist.\n");
        return 1;
    }

    if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
        wprintf(L"Source is a directory. Please specify a file.\n");
        return 1;
    }

    // 대상 파일이 이미 존재하는지 확인
    if (GetFileAttributesW(dstPath) != INVALID_FILE_ATTRIBUTES) {
        wprintf(L"Destination file already exists. Overwrite? (y/n): ");
        if (wscanf_s(L"%s", answer, 10) == 1 &&
            (wcscmp(answer, L"y") == 0 || wcscmp(answer, L"Y") == 0)) {
            // 기존 파일 삭제
            if (!DeleteFileW(dstPath)) {
                wprintf(L"Failed to delete existing file: %d\n", GetLastError());
                return 1;
            }
        } else {
            wprintf(L"Copy cancelled.\n");
            return 0;
        }
    }

    // 파일 복사 실행
    if (CopyFileWithProgress(srcPath, dstPath)) {
        wprintf(L"File copy completed successfully.\n");
    } else {
        wprintf(L"File copy failed.\n");
        return 1;
    }

    return 0;
}

/*
 * 실습 과제:
 * 1. 위 코드의 TODO 부분을 완성하세요
 * 2. 큰 파일과 작은 파일로 복사를 테스트해보세요
 * 3. 복사 중에 Ctrl+C로 중단했을 때의 동작을 확인해보세요
 * 4. 디스크 공간이 부족한 상황을 시뮬레이션해보세요
 *
 * 추가 도전:
 * - 복사 속도(MB/s)를 계산하여 표시하는 기능 추가
 * - 여러 파일을 일괄 복사하는 기능 추가
 * - 복사 중 일시정지/재개 기능 추가
 * - 파일 검증(MD5, CRC 등)을 통한 무결성 확인 기능 추가
 */