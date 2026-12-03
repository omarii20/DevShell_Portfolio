import { Terminal, Download } from 'lucide-react'
import { FaGithub, FaLinkedin } from 'react-icons/fa'

export default function Header() {
  return (
    <header className="border-b border-border">
      <div className="max-w-7xl mx-auto px-6 py-5 flex items-center justify-between flex-wrap gap-4">

        {/* Logo */}
        <div className="flex items-center gap-3">
          <Terminal size={30} className="text-primary" />

          <h1 className="text-xl font-bold">
            <span className="text-primary">DevShell</span>
            <span className="text-text-primary"> Portfolio</span>
          </h1>
        </div>

        {/* Social Links */}
        <div className="flex items-center gap-6 flex-wrap">

          <a
            href="https://github.com/omarii20"
            target="_blank"
            rel="noopener noreferrer"
            className="flex items-center gap-2 text-text-secondary hover:text-primary transition-colors"
          >
            <FaGithub size={20} />
            <span>GitHub</span>
          </a>

          <a
            href="https://www.linkedin.com/in/mohamed-omarii-225790128"
            target="_blank"
            rel="noopener noreferrer"
            className="flex items-center gap-2 text-text-secondary hover:text-primary transition-colors"
          >
            <FaLinkedin size={20} />
            <span>LinkedIn</span>
          </a>

          <a
            href="/resume.pdf"
            download
            className="flex items-center gap-2 border border-primary text-primary px-4 py-2 rounded-md hover:bg-primary hover:text-background transition-colors"
          >
            <Download size={18} />
            <span>Download CV</span>
          </a>

        </div>
      </div>
    </header>
  )
}