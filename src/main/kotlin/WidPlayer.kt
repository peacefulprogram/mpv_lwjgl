import java.awt.Canvas

class WidPlayer {
    private val handle = initPlayer()

    fun open(file: String) {
        loadfile0(handle, file)
    }

    fun attach(canvas: Canvas) {
        attach0(handle, canvas)
    }

    fun detach() {
        detach0(handle)
    }

    fun dispose() {
        dispose0(handle)
    }

    companion object {
        @JvmStatic
        private external fun initPlayer(): Long

        @JvmStatic
        private external fun loadfile0(ptr: Long, file: String)

        @JvmStatic
        private external fun attach0(ptr: Long, canvas: Canvas)

        @JvmStatic
        private external fun detach0(ptr: Long)

        @JvmStatic
        private external fun dispose0(ptr: Long)
    }
}