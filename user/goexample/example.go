// Adapted from programs/develop/golang/example/example.go and colors.go.
package example

const (
	BtnExit = 1
	Btn1    = 2
	Btn2    = 3
	Red     = 0xff0000
	Green   = 0x008000
	Blue    = 0x0000ff
	White   = 0xffffff
	width   = 420
	height  = 200
)

func openWindow(x, y, w, h int, title string)
func rectangle(x, y, w, h, ink int)
func writeText(x, y int, ink int, label string)
func present()
func event() int
func debugTime()

type Button struct {
	label    string
	x, y, id int
}

//go:nosplit
func (button Button) make() {
	rectangle(button.x, button.y, len(button.label)*15, 30, Blue)
	writeText(button.x, button.y, White, button.label)
}

//go:nosplit
func (button Button) hit(x, y int) bool {
	return x >= button.x && x < button.x+len(button.label)*15 && y >= button.y && y < button.y+30
}

//go:nosplit
func RedrawAll(pos int, left, right Button) {
	rectangle(0, 0, width, height, White)
	rectangle(32, 80, 119, 1, Green)
	// The original kernel clipped off-screen bars. Limit the rectangle before
	// writing the native frame so the bar can move freely past either edge.
	x, end := pos, pos+100
	if x < 0 {
		x = 0
	}
	if end > width {
		end = width
	}
	if x < end {
		rectangle(x, 90, end-x, 30, Red)
	}
	left.make()
	right.make()
	present()
}

//go:nosplit
func Main() {
	pos := 160
	debugTime()
	openWindow(500, 250, width, height, "Example GoLang")
	left := Button{" <- ", 32, 128, Btn1}
	right := Button{" -> ", 310, 128, Btn2}
	for {
		RedrawAll(pos, left, right)
		p := event()
		x, y := p&65535, p>>16
		id := 0
		switch {
		case p == -1:
			id = BtnExit
		case left.hit(x, y):
			id = left.id
		case right.hit(x, y):
			id = right.id
		}
		switch id {
		case Btn1:
			pos -= 32
		case Btn2:
			pos += 32
		case BtnExit:
			return
		}
	}
}
