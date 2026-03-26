import org.lwjgl.opengl.GL
import org.lwjgl.opengl.GL11
import org.lwjgl.opengl.GL11.glClearColor
import org.lwjgl.opengl.WGL
import org.lwjgl.opengl.awt.AWTGLCanvas
import org.lwjgl.opengl.awt.GLData
import org.lwjgl.system.Library
import org.lwjgl.system.Platform
import java.awt.Graphics
import java.awt.event.ComponentAdapter
import java.awt.event.ComponentEvent
import java.awt.event.ComponentListener
import javax.swing.SwingUtilities

class MpvPlayer : AWTGLCanvas(GLData()) {

    private var handle: Long = 0

    private external fun initPlayer(): Long

    override fun initGL() {
        GL.createCapabilities()
        handle = initPlayer()
        glClearColor(0f, 0f, 0f, 1f)
    }

    override fun paintGL() {
        paintGL0(handle, framebufferWidth, framebufferHeight)
        swapBuffers()
    }

    private fun needUpdate() {
        SwingUtilities.invokeLater {
            render()
        }
    }

    private external fun paintGL0(handle: Long, width: Int, height: Int)

    fun playFile(file: String) {
        playFile(handle, file)
    }

    private external fun playFile(handle: Long, file: String)

    fun dispose() {
        dispose(handle)
    }

    private external fun dispose(handle: Long)

    companion object {
        init {
            System.loadLibrary("liblwjgl_mpv")
        }

        @JvmStatic
        fun getProcAddress(name: String): Long {
            return GL.getFunctionProvider()!!.getFunctionAddress(name)
        }
    }
}