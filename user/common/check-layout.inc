; kernel/app/tasks.inc reserves the launch argument page below all four
; inline stacks. Relocatable procedure locals are not application addresses.
macro end?.virtual?
        if $$ relativeto 0
                if $$ >= 0x100400000 & $$ < 0x100800000
                        assert $ <= 0x1007ef000
                end if
        end if
        end virtual
end macro
