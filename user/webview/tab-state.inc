DISCLOSURE_MAX = 64
virtual at 0
hist_url rb HISTORY_MAX*(URL_MAX+1)
hist_pos rd HISTORY_MAX
hist_encoding rb HISTORY_MAX
hist_source rb HISTORY_MAX
tab_count rd 1
tab_at rd 1
tab_title rb 64
tab_toggles rd DISCLOSURE_MAX
tab_saved db ?
tab_plain db ?
tab_docx db ?
tab_http_encoding db ?
tab_size rd 1
tab_path rb PROCESS_PATH_BYTES
align 8
tab_raw rq 1
TAB_BYTES = $
assert tab_raw+8 = TAB_BYTES
end virtual
