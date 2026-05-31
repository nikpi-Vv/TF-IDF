$pass = 0
$fail = 0
$binary = ".\tfidf.exe"
if (-not (Test-Path $binary)) { $binary = ".\tfidf" }
if (-not (Test-Path $binary)) {
    Write-Host "ERROR: binary not found. Run 'make' first." -ForegroundColor Red
    exit 1
}

function Check($desc, $query, $expected) {
    $result = $query | & $binary 2>&1 | Out-String
    if ($expected -eq "" -or $result -match [regex]::Escape($expected)) {
        Write-Host "  [PASS] $desc" -ForegroundColor Green
        $script:pass++
    } else {
        Write-Host "  [FAIL] $desc" -ForegroundColor Red
        Write-Host "         query:    $query"
        Write-Host "         expected: $expected"
        $script:fail++
    }
}

Write-Host "============================================"
Write-Host " TF-IDF Test Suite"
Write-Host "============================================"
Write-Host ""

Write-Host "[1] WORD - word statistics"
Write-Host "----------------------------------------"
Check "rare word (df=1) -> high IDF"          "WORD reinforcement"            "IDF: 1.6094"
Check "word in 2 docs -> lower IDF"           "WORD dropout"                  "IDF: 0.9163"
Check "word in 2 docs -> df=2"                "WORD dropout"                  "Documents with word: 2"
Check "unknown word -> df=0"                  "WORD nonexistent"              "Documents with word: 0"
Check "unknown word -> IDF=0"                 "WORD nonexistent"              "IDF: 0.0000"
Check "existing word -> Appears in shown"     "WORD reinforcement"            "Appears in:"
Check "WORD no args -> error"                 "WORD"                          "Error:"
Write-Host ""

Write-Host "[2] WORD_IN_DOC - word in document"
Write-Host "----------------------------------------"
Check "word exists -> Count=3"                "WORD_IN_DOC neural doc2.txt"   "Count: 3"
Check "word exists -> TF calculated"          "WORD_IN_DOC neural doc2.txt"   "TF: 0.0500"
Check "word exists -> TF-IDF calculated"      "WORD_IN_DOC neural doc2.txt"   "TF-IDF: 0.0255"
Check "gradient in doc1 -> Count=1"           "WORD_IN_DOC gradient doc1.txt" "Count: 1"
Check "word not in doc -> Count=0"            "WORD_IN_DOC python doc1.txt"   "Count: 0"
Check "word not in doc -> TF=0"               "WORD_IN_DOC python doc1.txt"   "TF: 0.0000"
Check "nonexistent doc -> error"              "WORD_IN_DOC python doc99.txt"  "Error:"
Check "WORD_IN_DOC no args -> error"          "WORD_IN_DOC"                   "Error:"
Write-Host ""

Write-Host "[3] DOC - document statistics"
Write-Host "----------------------------------------"
Check "doc1 -> top word is algorithms"        "DOC doc1.txt"                  "algorithms"
Check "doc3 -> top word is data"              "DOC doc3.txt"                  "data"
Check "doc5 -> top word is reinforcement"     "DOC doc5.txt"                  "reinforcement"
Check "doc -> Total words shown"              "DOC doc1.txt"                  "Total words:"
Check "doc -> Unique words shown"             "DOC doc1.txt"                  "Unique words:"
Check "doc -> Top words shown"                "DOC doc1.txt"                  "Top words:"
Check "nonexistent doc -> error"              "DOC doc99.txt"                 "Error:"
Check "DOC no args -> error"                  "DOC"                           "Error:"
Write-Host ""

Write-Host "[4] QUERY - document search"
Write-Host "----------------------------------------"
Check "machine learning -> doc1 is first"     "QUERY machine learning"        "1. doc1.txt"
Check "neural network -> doc2 is first"       "QUERY neural network training" "1. doc2.txt"
Check "unique words -> only doc5"             "QUERY reinforcement agent"     "1. doc5.txt"
Check "QUERY no args -> error"                "QUERY"                         "Error:"
Write-Host ""

Write-Host "[5] Invalid queries"
Write-Host "----------------------------------------"
Check "unknown command -> error"              "BLABLA test"                   "Error:"
Check "empty input -> no crash"               " "                             ""
Write-Host ""

Write-Host "============================================"
if ($fail -eq 0) {
    Write-Host " Results: $pass passed, $fail failed" -ForegroundColor Green
    Write-Host " All tests passed!" -ForegroundColor Green
} else {
    Write-Host " Results: $pass passed, $fail failed" -ForegroundColor Red
    Write-Host " Some tests failed, check output above." -ForegroundColor Red
}
Write-Host "============================================"
