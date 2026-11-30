\page fsm Автомат конечных состояний

## Автомат проверки 

Автомат описан в proccessor.c: таблица ::proccessor (::FiniteStateMachine) хранит
для каждого ::State четыре обработчика - `on_enter`, `on_exit`, `proccess`,
`handle_event`. События (::Event) поднимаются через proccessor_raise_event();
аварийное AlertActive поднимается через proccessor_force_raise_event() и
вытесняет любое другое. Обработчики состояний Generation и HardwareFail
подменяются в resolver.c в зависимости от типа компонента (::ResolveType).

\dot
digraph fsm {
    rankdir=LR; node [shape=box, fontsize=10]; edge [fontsize=9];
    Idle      [label="Idle_Setting"];
    Comm      [label="Commutation"];
    WaitAlert [label="MultiPoleWaitAlert\n(только щупы)"];
    Count     [label="MultiPoleCountdown\n(только щупы)"];
    Gen       [label="Generation"];
    Pass      [label="TestPassed"];
    Fail      [label="TestFailed"];
    Done      [label="TestSequenceComplete"];
    HW        [label="HardwareFail", style=filled, fillcolor="#ffd0d0"];

    Idle -> Comm       [label="TestConfirmedByUser"];
    Comm -> Gen        [label="CommutationComplete"];
    Comm -> WaitAlert  [label="Probe"];
    WaitAlert -> Count [label="AlertActive"];
    Count -> Gen       [label="CountdownComplete"];
    Gen -> Pass;
    Gen -> Fail;
    Pass -> Comm       [label="TestResultRecorded"];
    Fail -> Comm       [label="TestResultRecorded"];
    Pass -> Done       [label="TestSequenceFinished"];
    Fail -> Done       [label="TestSequenceFinished"];
    Done -> Idle       [label="ReturnToIdle"];
    HW -> Idle         [label="EnterAccepted"];
}
\enddot

Из любого состояния по AlertActive автомат уходит в HardwareFail.