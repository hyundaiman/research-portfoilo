# Implementation of a Converged Transport and Core Network Testbed for 6G

- **저자**: Hyeongjun Jeon (1저자), **Daehyeon Nam (2저자)**, Eungsu Kim, Sanghui Lee, Jaewook Lee (교신저자)
- **소속**: Department of Information and Communication Engineering / Department of Intelligent Robot Engineering, Pukyong National University
- **학회**: ICOIN 2026 (국제학회)
- **지원**: NRF Korea Grant funded by MSIT (No. RS-2025-00558169), IITP Grant funded by MSIT (No. RS-2023-00225468)

## 개요

접근망(UE/RAN)–전송망–코어망을 3개의 VM으로 명확히 분리하여, 모든 트래픽이 전송망을 강제로 경유하도록(enforced path) 설계한 6G 전송-코어 통합 테스트베드입니다. 기존 5G 코어가 GTP 터널 같은 논리적 경로만 관리하고 전송망의 물리적 경로 특성을 반영하지 못한다는 한계를 지적하며, 전송망 컨트롤러와 코어망 제어 기능을 연동하는 구조를 제안합니다.

## 테스트베드 구성

- **App1**: UE/RAN 에뮬레이션 (intnet1에 연결)
- **Mininet VM**: 전송망 도메인 — Open vSwitch s1/s2 + 라우터 r1 (두 L2 도메인을 분리하는 유일한 L3 게이트웨이)
- **App2**: Open5GS 기반 5G 코어 (intnet2에 연결)
- App1/App2는 서로 다른 NAT 네트워크(NAT1/NAT2)에 격리, 모든 트래픽은 r1을 통해서만 라우팅

## 핵심 결과

- traceroute로 App1→App2 경로가 s1 → r1 → s2를 강제로 경유함을 확인
- ICMP ping으로 End-to-End 정상 전달 및 baseline RTT 측정
- Open5GS + UERANSIM + Mininet만으로 전송-코어 연동 검증이 가능한 재현 가능한 테스트베드 구축

## 향후 연구

Open5GS 코어망 제어 기능과 Mininet 기반 전송망 컨트롤러 간 제어 메시지 교환을 통해 전송망 상태 기반 데이터 평면 동적 최적화를 계획 — 이 구조는 이후 [2편(동계)](../02-6g-sdn-transport-core-integration)에서 5개 VM 규모의 GTP 터널링 기반 통합 테스트베드로 확장됩니다.

## 파일

- [`paper/paper.pdf`](./paper/paper.pdf) — 논문 원문 (영문)
- [`figures/`](./figures) — 테스트베드 토폴로지, traceroute/ping 결과
