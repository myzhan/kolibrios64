; BrowserTabs in tabs.cmm. Only the metadata block varies with path size.
macro browser_tabs
        tab_store rq 1
        active_tab rq 1
        tab_index rd 1
        tab_total rd 1
        tab_width rd 1
end macro

DISCLOSURE_MAX = 64
virtual at 0
; _history and its collection in history-storage.cmm. Active is one-based.
tab_history rq 1
tab_count rd 1
tab_capacity rd 1
tab_active rd 1
align 8
assert $ = 24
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

virtual at 0
visit_scroll rd 1
visit_encoding db 1
visit_source db 1
align 4
visit_page rd 1
align 8
visit_url rb URL_MAX+1
VISIT_BYTES = $
end virtual
