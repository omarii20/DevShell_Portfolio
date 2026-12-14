import Terminal from './Terminal'
import DeveloperProfile from './DeveloperProfile'

export default function HeroSection() {
  return (
    <section className="max-w-7xl mx-auto px-6 py-10">

      <div className="border border-primary/40 rounded-xl bg-surface overflow-hidden">

        {/* Terminal Window Header */}
        <div className="flex items-center gap-2 px-5 py-4 border-b border-border">

          <div className="w-3 h-3 rounded-full bg-red-500" />
          <div className="w-3 h-3 rounded-full bg-yellow-500" />
          <div className="w-3 h-3 rounded-full bg-green-500" />

          <span className="flex-1 text-center text-sm text-text-secondary">
            devshell — bash
          </span>

        </div>

        {/* Terminal Window Content */}
        <div className="grid grid-cols-1 lg:grid-cols-[2fr_1fr]">

          <Terminal />

          <div className="border-t lg:border-t-0 lg:border-l border-border">
            <DeveloperProfile />
          </div>

        </div>

      </div>

    </section>
  )
}